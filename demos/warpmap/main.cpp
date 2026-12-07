#include "nabla.h"
#include "nbl/application_templates/BasicMultiQueueApplication.hpp"
#include "nbl/video/surface/CSurfaceVulkan.h"
#include "nbl/video/utilities/CSimpleResizeSurface.h"
#include "nbl/video/utilities/CDefaultSwapchainFramebuffers.h"

#include "nbl/ui/ICursorControl.h"

#include "nbl/ext/ImGui/ImGui.h"
#include "imgui/imgui.h"

#include "warpmap/keys.hpp"
#include "warpmap/builtin/CArchive.h"

#include <chrono>
#include <filesystem>
#include <mutex>

using namespace nbl;
using namespace nbl::core;
using namespace nbl::hlsl;
using namespace nbl::system;
using namespace nbl::asset;
using namespace nbl::ui;
using namespace nbl::video;

#include "app_resources/common.hlsl"

class CUIFramebuffers final : public CDefaultSwapchainFramebuffers
{
public:
	CUIFramebuffers(ILogicalDevice* device, const E_FORMAT format) : CDefaultSwapchainFramebuffers(device, format, Dependencies)
	{
		m_colorAttachments[0] = { {
			{.format = format, .samples = IGPUImage::ESCF_1_BIT, .mayAlias = false},
			/*.loadOp = */IGPURenderpass::LOAD_OP::LOAD,
			/*.storeOp = */IGPURenderpass::STORE_OP::STORE,
			/*.initialLayout = */IGPUImage::LAYOUT::TRANSFER_DST_OPTIMAL,
			/*.finalLayout = */IGPUImage::LAYOUT::PRESENT_SRC
		} };
		m_colorAttachments[1] = IGPURenderpass::SCreationParams::ColorAttachmentsEnd;
		m_params.colorAttachments = m_colorAttachments;
	}

protected:
	bool onCreateSwapchain_impl(const uint8_t qFam) override
	{
		const auto* swapchain = getSwapchain();
		const auto& sharedParams = swapchain->getCreationParameters().sharedParams;
		for (uint32_t i = 0u; i < swapchain->getImageCount(); i++)
		{
			auto view = m_device->createImageView({
				.subUsages = IGPUImage::EUF_NONE,
				.image = smart_refctd_ptr<IGPUImage>(getImage(i)),
				.viewType = IGPUImageView::ET_2D,
				.format = getImage(i)->getCreationParameters().format
			});
			if (!view)
				return false;
			m_framebuffers[i] = createFramebuffer({ {
				.renderpass = smart_refctd_ptr<IGPURenderpass>(getRenderpass()),
				.colorAttachments = &view.get(),
				.width = sharedParams.width,
				.height = sharedParams.height
			} });
			if (!m_framebuffers[i])
				return false;
		}
		return true;
	}

private:
	using dependency_t = IGPURenderpass::SCreationParams::SSubpassDependency;
	constexpr static inline dependency_t Dependencies[] = {
		{
			.srcSubpass = dependency_t::External,
			.dstSubpass = 0,
			.memoryBarrier = {
				.srcStageMask = PIPELINE_STAGE_FLAGS::BLIT_BIT, .srcAccessMask = ACCESS_FLAGS::TRANSFER_WRITE_BIT,
				.dstStageMask = PIPELINE_STAGE_FLAGS::COLOR_ATTACHMENT_OUTPUT_BIT, .dstAccessMask = ACCESS_FLAGS::COLOR_ATTACHMENT_READ_BIT | ACCESS_FLAGS::COLOR_ATTACHMENT_WRITE_BIT
			}
		},
		{
			.srcSubpass = 0,
			.dstSubpass = dependency_t::External,
			.memoryBarrier = {
				.srcStageMask = PIPELINE_STAGE_FLAGS::COLOR_ATTACHMENT_OUTPUT_BIT, .srcAccessMask = ACCESS_FLAGS::COLOR_ATTACHMENT_WRITE_BIT
			}
		},
		IGPURenderpass::SCreationParams::DependenciesEnd
	};

	IGPURenderpass::SCreationParams::SColorAttachmentDescription m_colorAttachments[2];
};

class CWindowCallback final : public ISimpleManagedSurface::ICallback
{
public:
	template<typename Event, typename Channel>
	struct SChannel
	{
		smart_refctd_ptr<Channel> channel;
		std::chrono::microseconds lastConsumed = {};

		void consume(std::vector<Event>& out)
		{
			for (const auto& e : channel->getEvents())
				if (e.timeStamp > lastConsumed)
				{
					out.push_back(e);
					lastConsumed = e.timeStamp;
				}
		}
	};

	void consume(std::vector<SMouseEvent>& mouse, std::vector<SKeyboardEvent>& keyboard)
	{
		std::lock_guard lock(m_mutex);
		for (auto& c : m_mice)
			c.consume(mouse);
		for (auto& c : m_keyboards)
			c.consume(keyboard);
	}

private:
	void onMouseConnected_impl(smart_refctd_ptr<IMouseEventChannel>&& channel) override
	{
		std::lock_guard lock(m_mutex);
		m_mice.push_back({ .channel = std::move(channel) });
	}
	void onMouseDisconnected_impl(IMouseEventChannel* channel) override
	{
		std::lock_guard lock(m_mutex);
		std::erase_if(m_mice, [channel](const auto& c) { return c.channel.get() == channel; });
	}
	void onKeyboardConnected_impl(smart_refctd_ptr<IKeyboardEventChannel>&& channel) override
	{
		std::lock_guard lock(m_mutex);
		m_keyboards.push_back({ .channel = std::move(channel) });
	}
	void onKeyboardDisconnected_impl(IKeyboardEventChannel* channel) override
	{
		std::lock_guard lock(m_mutex);
		std::erase_if(m_keyboards, [channel](const auto& c) { return c.channel.get() == channel; });
	}

	std::mutex m_mutex;
	std::vector<SChannel<SMouseEvent, IMouseEventChannel>> m_mice;
	std::vector<SChannel<SKeyboardEvent, IKeyboardEventChannel>> m_keyboards;
};

class WarpMapApp final : public application_templates::BasicMultiQueueApplication
{
	using base_t = application_templates::BasicMultiQueueApplication;
	using surface_t = CSimpleResizeSurface<CUIFramebuffers>;
	using ui_t = nbl::ext::imgui::UI;

	constexpr static inline uint32_t RenderWidth = 1280;
	constexpr static inline uint32_t RenderHeight = 720;
	constexpr static inline E_FORMAT RenderFormat = EF_R16G16B16A16_SFLOAT;

public:
	using base_t::base_t;

	bool onAppInitialized(smart_refctd_ptr<ISystem>&& system) override
	{
		if (!base_t::onAppInitialized(std::move(system)))
			return false;

		m_queue = getGraphicsQueue();
		if (!m_surface)
			return logFail("Could not create the window surface!");

		ISwapchain::SCreationParams swapchainParams = { .surface = smart_refctd_ptr<ISurface>(m_surface->getSurface()) };
		if (!swapchainParams.deduceFormat(m_physicalDevice))
			return logFail("Could not choose a swapchain format!");
		auto scResources = std::make_unique<CUIFramebuffers>(m_device.get(), swapchainParams.surfaceFormat.format);
		auto* const renderpass = scResources->getRenderpass();
		if (!renderpass || !m_surface->init(m_queue, std::move(scResources), swapchainParams.sharedParams))
			return logFail("Could not initialize the surface!");

		m_assetMgr = make_smart_refctd_ptr<IAssetManager>(smart_refctd_ptr(m_system));

		if (!createComputePipeline())
			return false;
		if (!createStorageImage())
			return false;
		if (!loadEnvMap(WARPMAP_ASSET_DIR "/envmap_2.exr"))
			return false;
		if (!createUI(renderpass))
			return false;

		m_frameSemaphore = m_device->createSemaphore(m_frameIx);
		auto pool = m_device->createCommandPool(m_queue->getFamilyIndex(), IGPUCommandPool::CREATE_FLAGS::RESET_COMMAND_BUFFER_BIT);
		if (!m_frameSemaphore || !pool || !pool->createCommandBuffers(IGPUCommandPool::BUFFER_LEVEL::PRIMARY, { &m_cmdbuf,1 }))
			return logFail("Could not create the frame semaphore or command buffer!");

		m_logger->log("Showing the environment map with an ImGui panel, close the window to exit.", ILogger::ELL_INFO);
		return true;
	}

	void workLoopBody() override
	{
		const ISemaphore::SWaitInfo prevFrame[] = { {.semaphore = m_frameSemaphore.get(), .value = m_frameIx} };
		if (m_device->blockForSemaphores(prevFrame) != ISemaphore::WAIT_RESULT::SUCCESS)
			return;

		const auto acquired = m_surface->acquireNextImage();
		if (!acquired)
			return;

		auto* const scResources = static_cast<CUIFramebuffers*>(m_surface->getSwapchainResources());
		IGPUImage* const swapchainImage = scResources->getImage(acquired.imageIndex);
		const auto& scParams = scResources->getSwapchain()->getCreationParameters().sharedParams;

		{
			m_mouseEvents.clear();
			m_keyboardEvents.clear();
			m_windowCallback->consume(m_mouseEvents, m_keyboardEvents);
			const auto cursor = m_window->getCursorControl()->getPosition();
			const ui_t::SUpdateParameters params = {
				.mousePosition = float32_t2(cursor.x, cursor.y) - float32_t2(m_window->getX(), m_window->getY()),
				.displaySize = float32_t2(scParams.width, scParams.height),
				.mouseEvents = m_mouseEvents,
				.keyboardEvents = m_keyboardEvents
			};
			m_ui->update(params);
		}

		using image_barrier_t = IGPUCommandBuffer::SPipelineBarrierDependencyInfo::image_barrier_t;
		const IGPUImage::SSubresourceRange colorRange = { .aspectMask = IGPUImage::EAF_COLOR_BIT, .baseMipLevel = 0, .levelCount = 1, .baseArrayLayer = 0, .layerCount = 1 };

		m_cmdbuf->reset(IGPUCommandBuffer::RESET_FLAGS::NONE);
		m_cmdbuf->begin(IGPUCommandBuffer::USAGE::ONE_TIME_SUBMIT_BIT);

		{
			const image_barrier_t barrier[] = { {
				.barrier = {.dep = {
					.srcStageMask = PIPELINE_STAGE_FLAGS::BLIT_BIT, .srcAccessMask = ACCESS_FLAGS::NONE,
					.dstStageMask = PIPELINE_STAGE_FLAGS::COMPUTE_SHADER_BIT, .dstAccessMask = ACCESS_FLAGS::SHADER_WRITE_BITS
				}},
				.image = m_storageImage.get(), .subresourceRange = colorRange,
				.oldLayout = IGPUImage::LAYOUT::UNDEFINED, .newLayout = IGPUImage::LAYOUT::GENERAL
			} };
			m_cmdbuf->pipelineBarrier(E_DEPENDENCY_FLAGS::EDF_NONE, { .imgBarriers = barrier });
		}

		{
			const PushConstants pc = {
				.width = RenderWidth,
				.height = RenderHeight,
				.exposure = std::exp2(m_settings.exposureStops)
			};
			m_cmdbuf->bindComputePipeline(m_pipeline.get());
			const IGPUDescriptorSet* ds = m_descriptorSet.get();
			m_cmdbuf->bindDescriptorSets(EPBP_COMPUTE, m_pipeline->getLayout(), 0, 1, &ds);
			m_cmdbuf->pushConstants(m_pipeline->getLayout(), ShaderStage::ESS_COMPUTE, 0, sizeof(pc), &pc);
			m_cmdbuf->dispatch((RenderWidth + WorkgroupSizeX - 1) / WorkgroupSizeX, (RenderHeight + WorkgroupSizeY - 1) / WorkgroupSizeY, 1);
		}

		{
			const image_barrier_t barriers[] = {
				{
					.barrier = {.dep = {
						.srcStageMask = PIPELINE_STAGE_FLAGS::COMPUTE_SHADER_BIT, .srcAccessMask = ACCESS_FLAGS::SHADER_WRITE_BITS,
						.dstStageMask = PIPELINE_STAGE_FLAGS::BLIT_BIT, .dstAccessMask = ACCESS_FLAGS::TRANSFER_READ_BIT
					}},
					.image = m_storageImage.get(), .subresourceRange = colorRange,
					.oldLayout = IGPUImage::LAYOUT::GENERAL, .newLayout = IGPUImage::LAYOUT::TRANSFER_SRC_OPTIMAL
				},
				{
					.barrier = {.dep = {
						.srcStageMask = PIPELINE_STAGE_FLAGS::NONE, .srcAccessMask = ACCESS_FLAGS::NONE,
						.dstStageMask = PIPELINE_STAGE_FLAGS::BLIT_BIT, .dstAccessMask = ACCESS_FLAGS::TRANSFER_WRITE_BIT
					}},
					.image = swapchainImage, .subresourceRange = colorRange,
					.oldLayout = IGPUImage::LAYOUT::UNDEFINED, .newLayout = IGPUImage::LAYOUT::TRANSFER_DST_OPTIMAL
				}
			};
			m_cmdbuf->pipelineBarrier(E_DEPENDENCY_FLAGS::EDF_NONE, { .imgBarriers = barriers });
		}

		{
			const IGPUCommandBuffer::SImageBlit region = {
				.srcMinCoord = {0, 0, 0},
				.srcMaxCoord = {RenderWidth, RenderHeight, 1},
				.dstMinCoord = {0, 0, 0},
				.dstMaxCoord = {scParams.width, scParams.height, 1}
			};
			m_cmdbuf->blitImage(m_storageImage.get(), IGPUImage::LAYOUT::TRANSFER_SRC_OPTIMAL, swapchainImage, IGPUImage::LAYOUT::TRANSFER_DST_OPTIMAL, { &region,1 }, ISampler::ETF_LINEAR);
		}

		{
			const VkRect2D area = { .offset = {0, 0}, .extent = {scParams.width, scParams.height} };
			const IGPUCommandBuffer::SClearColorValue clearValue = { .float32 = {0.0f, 0.0f, 0.0f, 1.0f} };
			const IGPUCommandBuffer::SRenderpassBeginInfo beginInfo = {
				.framebuffer = scResources->getFramebuffer(acquired.imageIndex),
				.colorClearValues = &clearValue,
				.renderArea = area
			};
			m_cmdbuf->beginRenderPass(beginInfo, IGPUCommandBuffer::SUBPASS_CONTENTS::INLINE);

			const auto* pipeline = m_ui->getPipeline();
			m_cmdbuf->bindGraphicsPipeline(pipeline);
			const IGPUDescriptorSet* ds = m_uiDescriptorSet.get();
			m_cmdbuf->bindDescriptorSets(EPBP_GRAPHICS, pipeline->getLayout(), 0, 1, &ds);
			m_ui->render(m_cmdbuf.get(), { .semaphore = m_frameSemaphore.get(), .value = m_frameIx + 1 });

			m_cmdbuf->endRenderPass();
		}

		m_cmdbuf->end();

		const IQueue::SSubmitInfo::SSemaphoreInfo rendered[] = { {
			.semaphore = m_frameSemaphore.get(),
			.value = ++m_frameIx,
			.stageMask = PIPELINE_STAGE_FLAGS::ALL_COMMANDS_BITS
		} };
		{
			const IQueue::SSubmitInfo::SSemaphoreInfo acquireWait[] = { {
				.semaphore = acquired.semaphore,
				.value = acquired.acquireCount,
				.stageMask = PIPELINE_STAGE_FLAGS::BLIT_BIT
			} };
			const IQueue::SSubmitInfo::SCommandBufferInfo cmdbufs[] = { {.cmdbuf = m_cmdbuf.get()} };
			const IQueue::SSubmitInfo infos[] = { {
				.waitSemaphores = acquireWait,
				.commandBuffers = cmdbufs,
				.signalSemaphores = rendered
			} };
			if (m_queue->submit(infos) != IQueue::RESULT::SUCCESS)
			{
				m_frameIx--;
				return;
			}
		}

		m_surface->present(acquired.imageIndex, rendered);
	}

	bool keepRunning() override
	{
		return m_surface && !m_surface->irrecoverable();
	}

	bool onAppTerminated() override
	{
		if (m_device)
			m_device->waitIdle();
		m_uiDescriptorSet = nullptr;
		m_ui = nullptr;
		m_assetMgr = nullptr;
		m_cmdbuf = nullptr;
		m_frameSemaphore = nullptr;
		m_descriptorSet = nullptr;
		m_pipeline = nullptr;
		m_storageImage = nullptr;
		m_envMap = nullptr;
		m_surface = nullptr;
		m_window = nullptr;
		m_windowCallback = nullptr;
		m_winMgr = nullptr;
		return base_t::onAppTerminated();
	}

protected:
	bool isComputeOnly() const override { return false; }

	IAPIConnection::SFeatures getAPIFeaturesToEnable() override
	{
		auto retval = base_t::getAPIFeaturesToEnable();
		retval.swapchainMode = E_SWAPCHAIN_MODE::ESM_SURFACE;
		return retval;
	}

	SPhysicalDeviceFeatures getRequiredDeviceFeatures() const override
	{
		auto retval = base_t::getRequiredDeviceFeatures();
		retval.swapchainMode = E_SWAPCHAIN_MODE::ESM_SURFACE;
		return retval;
	}

	void filterDevices(core::set<IPhysicalDevice*>& physicalDevices) const override
	{
		base_t::filterDevices(physicalDevices);

		const SPhysicalDeviceFilter::SurfaceCompatibility surfaces[] = { {.surface = getSurface(), .presentationQueueFlags = IQueue::FAMILY_FLAGS::GRAPHICS_BIT} };
		SPhysicalDeviceFilter filter = {};
		filter.requiredSurfaceCompatibilities = surfaces;
		filter(physicalDevices);
	}

private:
	ISurface* getSurface() const
	{
		auto* self = const_cast<WarpMapApp*>(this);
		if (!m_surface)
		{
			self->m_winMgr = IWindowManagerWin32::create();
			if (!m_winMgr)
				return nullptr;

			IWindow::SCreationParams params = {};
			self->m_windowCallback = make_smart_refctd_ptr<CWindowCallback>();
			params.callback = smart_refctd_ptr(m_windowCallback);
			params.x = 32;
			params.y = 32;
			params.width = RenderWidth;
			params.height = RenderHeight;
			params.flags = IWindow::ECF_CAN_MAXIMIZE | IWindow::ECF_CAN_MINIMIZE | IWindow::ECF_CAN_RESIZE;
			params.windowCaption = "WarpMap Demo";
			self->m_window = m_winMgr->createWindow(std::move(params));
			if (!m_window)
				return nullptr;

			auto surface = CSurfaceVulkanWin32::create(smart_refctd_ptr(m_api), smart_refctd_ptr_static_cast<IWindowWin32>(m_window));
			self->m_surface = surface_t::create(std::move(surface));
		}
		return m_surface ? m_surface->getSurface() : nullptr;
	}

	bool createComputePipeline()
	{
		auto archive = make_smart_refctd_ptr<warpmap::builtin::CArchive>(smart_refctd_ptr(m_logger));
		const auto key = warpmap::builtin::get_spirv_key<"envmap.comp">(m_device.get());
		auto file = archive->getFile(key, IFileBase::ECF_READ, "");
		if (!file)
			return logFail("Could not find embedded shader \"%s\"!", key.c_str());

		ICPUBuffer::SCreationParams bufParams = {};
		bufParams.size = file->getSize();
		auto spirv = ICPUBuffer::create(std::move(bufParams));
		if (!spirv)
			return logFail("Could not allocate memory for the shader SPIR-V!");
		{
			IFile::success_t success;
			file->read(success, spirv->getPointer(), 0, file->getSize());
			if (!success)
				return logFail("Could not read the shader SPIR-V!");
		}
		auto shader = make_smart_refctd_ptr<IShader>(std::move(spirv), IShader::E_CONTENT_TYPE::ECT_SPIRV, std::string(key));

		const IGPUDescriptorSetLayout::SBinding bindings[] = {
			{
				.binding = 0,
				.type = IDescriptor::E_TYPE::ET_STORAGE_IMAGE,
				.createFlags = IGPUDescriptorSetLayout::SBinding::E_CREATE_FLAGS::ECF_NONE,
				.stageFlags = ShaderStage::ESS_COMPUTE,
				.count = 1
			},
			{
				.binding = 1,
				.type = IDescriptor::E_TYPE::ET_SAMPLED_IMAGE,
				.createFlags = IGPUDescriptorSetLayout::SBinding::E_CREATE_FLAGS::ECF_NONE,
				.stageFlags = ShaderStage::ESS_COMPUTE,
				.count = 1
			}
		};
		auto dsLayout = m_device->createDescriptorSetLayout(bindings);
		const SPushConstantRange pcRange = { .stageFlags = ShaderStage::ESS_COMPUTE, .offset = 0, .size = sizeof(PushConstants) };
		auto layout = m_device->createPipelineLayout({ &pcRange,1 }, smart_refctd_ptr(dsLayout));
		if (!layout)
			return logFail("Could not create the pipeline layout!");

		IGPUComputePipeline::SCreationParams params = {};
		params.layout = layout.get();
		params.shader.shader = shader.get();
		params.shader.entryPoint = "main";
		if (!m_device->createComputePipelines(nullptr, { &params,1 }, &m_pipeline))
			return logFail("Could not create the compute pipeline!");

		const IGPUDescriptorSetLayout* const layouts[] = { dsLayout.get() };
		auto pool = m_device->createDescriptorPoolForDSLayouts(IDescriptorPool::ECF_NONE, layouts);
		m_descriptorSet = pool ? pool->createDescriptorSet(smart_refctd_ptr(dsLayout)) : nullptr;
		if (!m_descriptorSet)
			return logFail("Could not create the descriptor set!");
		return true;
	}

	bool createStorageImage()
	{
		IGPUImage::SCreationParams params = {};
		params.type = IGPUImage::ET_2D;
		params.samples = IGPUImage::ESCF_1_BIT;
		params.format = RenderFormat;
		params.extent = { RenderWidth, RenderHeight, 1 };
		params.mipLevels = 1;
		params.arrayLayers = 1;
		params.usage = IGPUImage::EUF_STORAGE_BIT | IGPUImage::EUF_TRANSFER_SRC_BIT;
		m_storageImage = m_device->createImage(std::move(params));
		if (!m_storageImage)
			return logFail("Could not create the storage image!");
		m_storageImage->setObjectDebugName("WarpMap Output");

		auto reqs = m_storageImage->getMemoryReqs();
		reqs.memoryTypeBits &= m_physicalDevice->getDeviceLocalMemoryTypeBits();
		if (!m_device->allocate(reqs, { .dedication = m_storageImage.get() }).isValid())
			return logFail("Could not allocate memory for the storage image!");

		IGPUImageView::SCreationParams viewParams = {};
		viewParams.image = smart_refctd_ptr(m_storageImage);
		viewParams.viewType = IGPUImageView::ET_2D;
		viewParams.format = RenderFormat;
		auto view = m_device->createImageView(std::move(viewParams));
		if (!view)
			return logFail("Could not create the storage image view!");

		IGPUDescriptorSet::SDescriptorInfo info = {};
		info.desc = std::move(view);
		info.info.image.imageLayout = IGPUImage::LAYOUT::GENERAL;
		const IGPUDescriptorSet::SWriteDescriptorSet write = { .dstSet = m_descriptorSet.get(), .binding = 0, .arrayElement = 0, .count = 1, .info = &info };
		if (!m_device->updateDescriptorSets({ &write,1 }, {}))
			return logFail("Could not write the descriptor set!");
		return true;
	}

	bool loadEnvMap(const std::string& path)
	{
		IAssetLoader::SAssetLoadParams loadParams = {};
		loadParams.logger = m_logger.get();
		const auto bundle = m_assetMgr->getAsset(path, loadParams);
		const auto contents = bundle.getContents();
		if (contents.empty() || bundle.getAssetType() != IAsset::ET_IMAGE)
			return logFail("Could not load the environment map \"%s\"!", path.c_str());
		const auto cpuImage = IAsset::castDown<ICPUImage>(contents[0]);
		const auto& cpuParams = cpuImage->getCreationParameters();
		m_logger->log("Loaded \"%s\": %ux%u, E_FORMAT %u", ILogger::ELL_INFO, path.c_str(), cpuParams.extent.width, cpuParams.extent.height, static_cast<uint32_t>(cpuParams.format));

		constexpr E_FORMAT EnvMapFormat = EF_R32G32B32A32_SFLOAT;
		{
			IGPUImage::SCreationParams params = {};
			params.type = IGPUImage::ET_2D;
			params.samples = IGPUImage::ESCF_1_BIT;
			params.format = EnvMapFormat;
			params.extent = cpuParams.extent;
			params.mipLevels = 1;
			params.arrayLayers = 1;
			params.usage = IGPUImage::EUF_SAMPLED_BIT | IGPUImage::EUF_TRANSFER_DST_BIT;
			m_envMap = m_device->createImage(std::move(params));
			if (!m_envMap)
				return logFail("Could not create the environment map image!");
			m_envMap->setObjectDebugName("WarpMap Environment Map");
			auto reqs = m_envMap->getMemoryReqs();
			reqs.memoryTypeBits &= m_physicalDevice->getDeviceLocalMemoryTypeBits();
			if (!m_device->allocate(reqs, { .dedication = m_envMap.get() }).isValid())
				return logFail("Could not allocate memory for the environment map!");
		}

		{
			using image_barrier_t = IGPUCommandBuffer::SPipelineBarrierDependencyInfo::image_barrier_t;
			const IGPUImage::SSubresourceRange colorRange = { .aspectMask = IGPUImage::EAF_COLOR_BIT, .baseMipLevel = 0, .levelCount = 1, .baseArrayLayer = 0, .layerCount = 1 };

			SIntendedSubmitInfo submit = {};
			submit.queue = m_queue;
			const auto result = m_utils->autoSubmit(submit, [&](SIntendedSubmitInfo& nextSubmit) -> bool
			{
				const image_barrier_t toTransfer[] = { {
					.barrier = {.dep = {
						.srcStageMask = PIPELINE_STAGE_FLAGS::NONE, .srcAccessMask = ACCESS_FLAGS::NONE,
						.dstStageMask = PIPELINE_STAGE_FLAGS::COPY_BIT, .dstAccessMask = ACCESS_FLAGS::TRANSFER_WRITE_BIT
					}},
					.image = m_envMap.get(), .subresourceRange = colorRange,
					.oldLayout = IGPUImage::LAYOUT::UNDEFINED, .newLayout = IGPUImage::LAYOUT::TRANSFER_DST_OPTIMAL
				} };
				nextSubmit.getCommandBufferForRecording()->cmdbuf->pipelineBarrier(E_DEPENDENCY_FLAGS::EDF_NONE, { .imgBarriers = toTransfer });

				if (!m_utils->updateImageViaStagingBuffer(nextSubmit, cpuImage->getBuffer()->getPointer(), cpuParams.format, m_envMap.get(), IGPUImage::LAYOUT::TRANSFER_DST_OPTIMAL, cpuImage->getRegions()))
					return false;

				const image_barrier_t toRead[] = { {
					.barrier = {.dep = {
						.srcStageMask = PIPELINE_STAGE_FLAGS::COPY_BIT, .srcAccessMask = ACCESS_FLAGS::TRANSFER_WRITE_BIT,
						.dstStageMask = PIPELINE_STAGE_FLAGS::COMPUTE_SHADER_BIT, .dstAccessMask = ACCESS_FLAGS::SAMPLED_READ_BIT
					}},
					.image = m_envMap.get(), .subresourceRange = colorRange,
					.oldLayout = IGPUImage::LAYOUT::TRANSFER_DST_OPTIMAL, .newLayout = IGPUImage::LAYOUT::READ_ONLY_OPTIMAL
				} };
				nextSubmit.getCommandBufferForRecording()->cmdbuf->pipelineBarrier(E_DEPENDENCY_FLAGS::EDF_NONE, { .imgBarriers = toRead });
				return true;
			});
			if (result.copy() != IQueue::RESULT::SUCCESS)
				return logFail("Could not upload the environment map!");
		}

		IGPUImageView::SCreationParams viewParams = {};
		viewParams.image = smart_refctd_ptr(m_envMap);
		viewParams.viewType = IGPUImageView::ET_2D;
		viewParams.format = EnvMapFormat;
		auto view = m_device->createImageView(std::move(viewParams));
		if (!view)
			return logFail("Could not create the environment map view!");

		IGPUDescriptorSet::SDescriptorInfo info = {};
		info.desc = std::move(view);
		info.info.image.imageLayout = IGPUImage::LAYOUT::READ_ONLY_OPTIMAL;
		const IGPUDescriptorSet::SWriteDescriptorSet write = { .dstSet = m_descriptorSet.get(), .binding = 1, .arrayElement = 0, .count = 1, .info = &info };
		if (!m_device->updateDescriptorSets({ &write,1 }, {}))
			return logFail("Could not write the environment map descriptor!");

		m_envMapName = std::filesystem::path(path).filename().string();
		return true;
	}

	bool createUI(IGPURenderpass* renderpass)
	{
		using binding_info_t = ui_t::SResourceParameters::SBindingInfo;
		constexpr binding_info_t TexturesInfo = { .setIx = 0, .bindingIx = 0 }, SamplersInfo = { .setIx = 0, .bindingIx = 1 };
		constexpr uint32_t TextureCount = 1;

		ui_t::SCreationParameters params = {};
		params.resources.texturesInfo = TexturesInfo;
		params.resources.samplersInfo = SamplersInfo;
		params.utilities = m_utils;
		params.transfer = m_queue;
		params.pipelineLayout = ui_t::createDefaultPipelineLayout(m_device.get(), TexturesInfo, SamplersInfo, TextureCount);
		params.assetManager = m_assetMgr;
		params.renderpass = smart_refctd_ptr<IGPURenderpass>(renderpass);
		m_ui = ui_t::create(std::move(params));
		if (!m_ui)
			return logFail("Could not create the ImGui UI!");

		const auto* dsLayout = m_ui->getPipeline()->getLayout()->getDescriptorSetLayouts()[TexturesInfo.setIx];
		auto pool = m_device->createDescriptorPoolForDSLayouts(IDescriptorPool::ECF_UPDATE_AFTER_BIND_BIT, { &dsLayout,1 });
		m_uiDescriptorSet = pool ? pool->createDescriptorSet(smart_refctd_ptr<const IGPUDescriptorSetLayout>(dsLayout)) : nullptr;
		if (!m_uiDescriptorSet)
			return logFail("Could not create the ImGui descriptor set!");

		IGPUDescriptorSet::SDescriptorInfo info = {};
		info.desc = smart_refctd_ptr<IGPUImageView>(m_ui->getFontAtlasView());
		info.info.image.imageLayout = IGPUImage::LAYOUT::READ_ONLY_OPTIMAL;
		const IGPUDescriptorSet::SWriteDescriptorSet write = {
			.dstSet = m_uiDescriptorSet.get(), .binding = TexturesInfo.bindingIx, .arrayElement = ui_t::FontAtlasTexId, .count = 1, .info = &info
		};
		if (!m_device->updateDescriptorSets({ &write,1 }, {}))
			return logFail("Could not write the ImGui descriptor set!");

		m_ui->registerListener([this]() { drawUI(); });
		return true;
	}

	void drawUI()
	{
		ImGui::SetNextWindowPos(ImVec2(16, 16), ImGuiCond_FirstUseEver);
		ImGui::Begin("WarpMap");
		ImGui::Text("%.1f FPS (%.2f ms)", ImGui::GetIO().Framerate, 1000.0f / ImGui::GetIO().Framerate);
		ImGui::Separator();
		ImGui::Text("%s", m_envMapName.c_str());
		ImGui::Text("%u x %u", m_envMap->getCreationParameters().extent.width, m_envMap->getCreationParameters().extent.height);
		ImGui::SliderFloat("Exposure", &m_settings.exposureStops, -10.0f, 10.0f, "%.1f stops");
		if (ImGui::Button("Reset"))
			m_settings = {};
		ImGui::End();
	}

	smart_refctd_ptr<IWindowManager> m_winMgr;
	smart_refctd_ptr<CWindowCallback> m_windowCallback;
	smart_refctd_ptr<IWindow> m_window;
	smart_refctd_ptr<surface_t> m_surface;
	CThreadSafeQueueAdapter* m_queue = nullptr;

	smart_refctd_ptr<IGPUComputePipeline> m_pipeline;
	smart_refctd_ptr<IGPUDescriptorSet> m_descriptorSet;
	smart_refctd_ptr<IGPUImage> m_storageImage;

	smart_refctd_ptr<ISemaphore> m_frameSemaphore;
	uint64_t m_frameIx = 0;
	smart_refctd_ptr<IGPUCommandBuffer> m_cmdbuf;

	smart_refctd_ptr<IGPUImage> m_envMap;
	std::string m_envMapName;

	smart_refctd_ptr<IAssetManager> m_assetMgr;
	smart_refctd_ptr<ui_t> m_ui;
	smart_refctd_ptr<IGPUDescriptorSet> m_uiDescriptorSet;
	std::vector<SMouseEvent> m_mouseEvents;
	std::vector<SKeyboardEvent> m_keyboardEvents;

	struct SSettings
	{
		float exposureStops = 0.0f;
	} m_settings;
};

NBL_MAIN_FUNC(WarpMapApp)
