require "vendor/premake/export-compile-commands"


outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

workspace "MinecraftClone"
	architecture "x64"
    location ("build/" .. _ACTION)

	configurations
	{
		"Debug",
		"Release",
		"Distribution"
	}

project "minecraft"
    location ("build/" .. _ACTION  .. "/apps/minecraft")
    kind "ConsoleApp"
	language "C++"

    targetdir ("build/bin/" .. outputdir .. "/%{prj.name}")
	objdir ("build/int/" .. outputdir .. "/%{prj.name}")

    files {
        "apps/%{prj.name}/src/**.hpp",
        "apps/%{prj.name}/src/**.h",
        "apps/%{prj.name}/src/**.cpp",
    }

    includedirs {
        "modules/voxel_engine/include"
    }

    links {
        "voxel_engine"
    }

    filter "system:windows"
		cppdialect "C++17"
		staticruntime "On"
		systemversion "latest"

		defines
		{
			"PLATFORM_WINDOWS"
		}

	filter "configurations:Debug"
		defines "DEBUG"
		symbols "On"
	
	filter "configurations:Release"
		defines "RELEASE"
		optimize "On"
	
	filter "configurations:Distribution"
		defines "DISTRIBUTION"
		optimize "On"



project "voxel_engine"
    location ("build/" .. _ACTION  .. "/modules/voxel_engine")
    kind "StaticLib"
	language "C++"

    targetdir ("build/bin/" .. outputdir .. "/%{prj.name}")
	objdir ("build/int/" .. outputdir .. "/%{prj.name}")
    
    files {
        "modules/%{prj.name}/include/**.hpp",
        "modules/%{prj.name}/include/**.h",
        "modules/%{prj.name}/src/**.hpp",
        "modules/%{prj.name}/src/**.h",
        "modules/%{prj.name}/src/**.cpp",
    }

    includedirs {
        "modules/voxel_engine/include"
    }

    filter "system:windows"
		cppdialect "C++17"
		staticruntime "On"
		systemversion "latest"

		defines
		{
			"PLATFORM_WINDOWS"
		}

	filter "configurations:Debug"
		defines "DEBUG"
		symbols "On"
	
	filter "configurations:Release"
		defines "RELEASE"
		optimize "On"
	
	filter "configurations:Distribution"
		defines "DISTRIBUTION"
		optimize "On"

