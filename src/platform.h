#ifndef PLATFORM_H
#define PLATFORM_H

#define MKXP_PLATFORM_WINDOWS 0
#define MKXP_PLATFORM_MACOS 0
#define MKXP_PLATFORM_LINUX 0

#if defined(_WIN32) || defined(_WIN64) || defined(__WIN32__) || defined(__NT__)
#undef MKXP_PLATFORM_WINDOWS
#define MKXP_PLATFORM_WINDOWS 1
#elif defined(__APPLE__) && defined(__MACH__)
#undef MKXP_PLATFORM_MACOS
#define MKXP_PLATFORM_MACOS 1
#elif defined(__linux__) && !defined(__ANDROID__)
#undef MKXP_PLATFORM_LINUX
#define MKXP_PLATFORM_LINUX 1
#else
#error "Unsupported platform"
#endif

namespace MKXPPlatform
{
	/* Checks for the presence of Steam Linux Runtime (pressure-vessel)
	   containerization */
	bool isPressureVessel();
}

#endif // PLATFORM_H
