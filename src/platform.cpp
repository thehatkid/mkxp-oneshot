#include "platform.h"

#include <SDL2/SDL_stdinc.h>

#if MKXP_PLATFORM_LINUX
#include <sys/stat.h>
#endif

namespace MKXPPlatform
{
	bool isPressureVessel()
	{
#if MKXP_PLATFORM_LINUX
		static const bool result = []() -> bool {
			struct stat st {};

			if (stat("/usr/lib/pressure-vessel", &st) == 0 && S_ISDIR(st.st_mode))
				return true;

			if (stat("/run/host", &st) == 0 && S_ISDIR(st.st_mode))
				if (stat("/.flatpak-info", &st) != 0)
					return true;

			return false;
		}();
		return result;
#else
		return false;
#endif
	}
}
