// Copyright (C) 2023-2025 - DevSH Graphics Programming Sp. z O.O.
// This file is part of the "Nabla Engine".
// For conditions of distribution and use, see copyright notice in nabla.h
#ifndef _ZEN_BUILTIN_RESOURCE_APPLICATION_HPP_INCLUDED_
#define _ZEN_BUILTIN_RESOURCE_APPLICATION_HPP_INCLUDED_

// we need a system, logger and an asset manager
#include "nbl/application_templates/MonoAssetManagerApplication.hpp"

namespace zen
{

// Virtual Inheritance because apps might end up doing diamond inheritance
class ZenBuiltinResourcesApplication : public virtual nbl::application_templates::MonoAssetManagerApplication
{
		using base_t = nbl::application_templates::MonoAssetManagerApplication;

	public:
		using base_t::base_t;

	protected:
		// need this one for skipping passing all args into ApplicationFramework
		ZenBuiltinResourcesApplication() = default;

		virtual bool onAppInitialized(nbl::core::smart_refctd_ptr<nbl::system::ISystem>&& system) override
		{
			if (!base_t::onAppInitialized(std::move(system)))
				return false;

#ifdef SHADER_ROOT
			m_system->mount(nbl::core::make_smart_refctd_ptr<nbl::system::CMountDirectoryArchive>(
				nbl::system::path(SHADER_ROOT), nbl::core::smart_refctd_ptr(m_logger), m_system.get()),
				std::filesystem::absolute("app_resources"));
#endif

			return true;
		}
};

}

#endif // _ZEN_BUILTIN_RESOURCE_APPLICATION_HPP_INCLUDED_