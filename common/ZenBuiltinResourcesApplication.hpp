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

        const nbl::system::path resourceRoot = nbl::system::executableDirectory() / "app_resources" / ZEN_DEMO_NAME;

        auto resourcePath(const nbl::system::path& relative) const
        {
            auto file = resourceRoot / relative;
            return std::filesystem::exists(file) ? file : nbl::system::path(ZEN_SOURCE_RESOURCES) / relative;
        }

        inline nbl::system::path assetPath(const nbl::system::path& relative)
        {
            return nbl::system::executableDirectory() / "assets" / relative;
        }

        auto shaderLoadParams() const
        {
            nbl::asset::IAssetLoader::SAssetLoadParams lp = {};
            lp.logger = m_logger.get();
            lp.workingDirectory = resourceRoot / "shaders";
#ifdef SHADER_ROOT
            if (!std::filesystem::exists(lp.workingDirectory)) lp.workingDirectory = SHADER_ROOT;
#endif
            return lp;
        }
};

}

#endif // _ZEN_BUILTIN_RESOURCE_APPLICATION_HPP_INCLUDED_
