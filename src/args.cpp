#include "../include/args.hpp"

Args::Args(int argc, char* argv[])
{
	this->parse(argc, argv);
}

Args::Args() {}

void Args::parse(int argc, char* argv[])
{
	for (size_t i = 0; i < argc; i++) {
		args.push_back(std::string(argv[i]));
	}
}

std::pair<std::string, std::string> Args::parse(std::string explicit_arg)
{
	size_t eq_sign_at = explicit_arg.find('=');
	return {
		explicit_arg.substr(0, eq_sign_at),
		explicit_arg.substr(eq_sign_at + 1)
	};
}

bool Args::has(const std::string& arg)
{
	auto it = std::find(args.begin(), args.end(), arg);
	return it != args.end();
}

bool Args::has(const char* arg)
{
	const auto _arg = std::string(arg);
	return this->has(_arg);
}

std::vector<std::string> Args::get(const std::string& arg)
{
	std::vector<std::string> out;
	auto it = std::find(args.begin(), args.end(), arg);
	++it; // Go to next
	while (it != args.end())
	{
		/*bool flag = it->find('-') != -1;
		bool option = it->find("--") != -1;
		bool has_val = it->find('=') != -1;
		if ((flag || option) && has_val) {
			++it;
			continue;
		}*/
		out.push_back(*it);
		++it;
	}
	return out;
}

std::vector<std::string> Args::get(const char* arg) {
	const auto _arg = std::string(arg);
	return this->get(_arg);
}