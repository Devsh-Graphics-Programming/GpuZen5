// Minimal Nabla windowed application: opens a single Win32 window and keeps
// running until the user closes it. No rendering yet - just the window.

#include "nabla.h"
#include "nbl/application_templates/MonoSystemMonoLoggerApplication.hpp"

#include <atomic>
#include <chrono>
#include <thread>

using namespace nbl;
using namespace nbl::core;
using namespace nbl::system;
using namespace nbl::ui;

class WarpMapApp final : public application_templates::MonoSystemMonoLoggerApplication
{
	using base_t = application_templates::MonoSystemMonoLoggerApplication;

	// Window events are delivered from the window manager's own thread
	class CloseCallback final : public IWindow::IEventCallback
	{
	public:
		std::atomic_bool closed = false;

	private:
		bool onWindowClosed_impl() override
		{
			closed = true;
			return true;
		}
	};

public:
	using base_t::base_t;

	bool onAppInitialized(smart_refctd_ptr<ISystem>&& system) override
	{
		if (!base_t::onAppInitialized(std::move(system)))
			return false;

		m_winMgr = IWindowManagerWin32::create();
		if (!m_winMgr)
			return logFail("Could not create the Win32 window manager!");

		m_callback = make_smart_refctd_ptr<CloseCallback>();

		IWindow::SCreationParams params = {};
		params.callback = smart_refctd_ptr(m_callback);
		params.x = 32;
		params.y = 32;
		params.width = 1280;
		params.height = 720;
		params.flags = IWindow::ECF_CAN_MAXIMIZE | IWindow::ECF_CAN_MINIMIZE | IWindow::ECF_CAN_RESIZE;
		params.windowCaption = "WarpMap Example";

		m_window = m_winMgr->createWindow(std::move(params));
		if (!m_window)
			return logFail("Could not create a window!");

		m_logger->log("Window created, close it to exit.", ILogger::ELL_INFO);
		return true;
	}

	void workLoopBody() override
	{
		// Nothing to draw yet, don't spin the CPU
		std::this_thread::sleep_for(std::chrono::milliseconds(16));
	}

	bool keepRunning() override { return !m_callback->closed; }

	bool onAppTerminated() override
	{
		m_window = nullptr;
		m_callback = nullptr;
		m_winMgr = nullptr;
		return base_t::onAppTerminated();
	}

private:
	smart_refctd_ptr<IWindowManager> m_winMgr;
	smart_refctd_ptr<CloseCallback> m_callback;
	smart_refctd_ptr<IWindow> m_window;
};

NBL_MAIN_FUNC(WarpMapApp)
