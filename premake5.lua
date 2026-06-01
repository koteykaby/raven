workspace "raven"
    architecture "x64"

    configurations
    {
        "Debug",
        "Release"
    }

    startproject "server"

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

project "server"
    location "server"

    kind "ConsoleApp"
    language "C++"
    cppdialect "C++20"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    files
    {
        "server/src/**.hpp",
        "server/src/**.h",
        "server/src/**.cpp",

        "shared/include/**.hpp",
        "shared/include/**.h",
        "shared/**.cpp",

        "dep/miniz/**.c",
        "dep/miniz/**.h"
    }

    includedirs
    {
        "server/src",
        "shared/include",

        "dep/miniz"
    }

    filter "system:windows"
        systemversion "latest"

        links
        {
            "Ws2_32"
        }

        defines
        {
            "_WIN32",
            "WIN32"
        }

    filter "configurations:Debug"
        runtime "Debug"
        symbols "On"
        defines { "DEBUG" }

    filter "configurations:Release"
        runtime "Release"
        optimize "On"
        defines { "NDEBUG" }

    filter {}