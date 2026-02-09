require "vendor/premake/export-compile-commands"


outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

workspace "MinecraftClone"
	architecture "x64"
    --location ("build/" .. _ACTION)
    
	configurations
	{
		"Debug",
		"Release",
		"Distribution"
	}

project "minecraft"
    -- location ("build/" .. _ACTION  .. "/apps/minecraft")
    location "apps/minecraft"
    kind "ConsoleApp"
	language "C++"
    cppdialect "C++20"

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
		staticruntime "off"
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
    --location ("build/" .. _ACTION  .. "/modules/voxel_engine")
    location "modules/voxel_engine"
    kind "StaticLib"
	language "C++"
    cppdialect "C++20"

    targetdir ("build/bin/" .. outputdir .. "/%{prj.name}")
	objdir ("build/int/" .. outputdir .. "/%{prj.name}")
    
    files {
        "modules/%{prj.name}/include/**.hpp",
        "modules/%{prj.name}/include/**.h",
        "modules/%{prj.name}/src/**.hpp",
        "modules/%{prj.name}/src/**.h",
        "modules/%{prj.name}/src/**.cpp",

		"vendor/glad/src/glad.c"
    }

    includedirs {
        "modules/voxel_engine/include",
		"vendor/glfw/include",
		"vendor/glad/include"
    }

	links {
		"glfw3"
	}

	libdirs {
		"vendor/glfw/lib"
	}

	linkoptions { "-static" }

    filter "system:windows"
		staticruntime "off"
		systemversion "latest"

		defines
		{
			"PLATFORM_WINDOWS"
		}

		links {
			"opengl32",
			"gdi32"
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


