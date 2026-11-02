#ifndef XDG_USER_DIRS_H
#define XDG_USER_DIRS_H

#include <string>
#include <map>

class XdgUserDirs
{
public:
	XdgUserDirs()
	{
		parse();
	}

	std::string get(const std::string& name, const std::string& fallback) const;
	std::string get(const std::string& name) const
	{
		return get(name, "");
	}

private:
	std::map<std::string, std::string> m_dirs;

	void parse();
};

#endif // XDG_USER_DIRS_H
