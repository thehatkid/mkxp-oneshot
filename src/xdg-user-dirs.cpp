#include "xdg-user-dirs.h"
#include <fstream>
#include <SDL2/SDL_stdinc.h>

void XdgUserDirs::parse()
{
	const char *home = SDL_getenv("HOME");
	if (!home || home[0] == '\0')
		return;

	std::string config;
	const char *configHome = SDL_getenv("XDG_CONFIG_HOME");
	if (configHome && configHome[0] != '\0')
		config = std::string(configHome) + "/user-dirs.dirs";
	else
		config = std::string(home) + "/.config/user-dirs.dirs";

	std::ifstream file(config);
	if (!file.is_open())
		return;

	std::string line;
	while (std::getline(file, line))
	{
		if (line.empty())
			continue;

		std::string::size_type len = line.size();
		std::string::size_type pos = 0;

		while (pos < len && (line[pos] == ' ' || line[pos] == '\t'))
			pos++;

		if (pos >= len || line[pos] == '#')
			continue;

		// Parse variable key
		std::string::size_type posMatch = pos;
		while (pos < len && line[pos] != ' ' && line[pos] != '\t' && line[pos] != '=')
			pos++;

		std::string key = line.substr(posMatch, pos - posMatch);

		// Check for 'XDG_xxx_DIR' format
		std::string::size_type xdgPrefixPos = key.find("XDG_");
		std::string::size_type xdgSuffixPos = key.rfind("_DIR");
		if (xdgPrefixPos != 0 || xdgSuffixPos == std::string::npos || xdgSuffixPos != (key.size() - 4))
			continue;

		std::string name = key.substr(4, xdgSuffixPos - 4);

		while (pos < len && line[pos] != '=')
			pos++;

		if (pos >= len)
			continue;

		pos++;

		while (pos < len && (line[pos] == ' ' || line[pos] == '\t'))
			pos++;

		// Parse variable value
		if (pos < len && line[pos] == '"')
			pos++;

		posMatch = pos;

		while (pos < len && line[pos] != '"')
			pos++;

		std::string value = line.substr(posMatch, pos - posMatch);

		// Fix escapings
		std::string::size_type strpos = 0;
		while ((strpos = value.find('\\', strpos)) != std::string::npos)
			value.erase(strpos, 1);

		// Replace $HOME with value from environment
		if ((strpos = value.find("$HOME/")) != std::string::npos)
			value.replace(strpos, 6, std::string(home) + "/");
		else if ((strpos = value.find("$HOME")) != std::string::npos)
			value.replace(strpos, 5, std::string(home));

		// Remove trailing slashes
		while (!value.empty() && (value.back() == '/' || value.back() == '\\'))
			value.pop_back();

		m_dirs[name] = value;
	}

	file.close();
}

std::string XdgUserDirs::get(const std::string& name, const std::string& fallback) const
{
	auto it = m_dirs.find(name);
	if (it != m_dirs.end())
		return it->second;
	if (!fallback.empty())
		return fallback;
	return "";
}
