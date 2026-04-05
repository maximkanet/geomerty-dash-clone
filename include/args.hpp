#include <map>
#include <string>
#include <vector>
#include <algorithm>

class Args {
	std::vector<std::string> args;
public:
	explicit Args(int, char*[]);
	Args();

	/*
	* Parse arguments
	*/
	void parse(int, char*[]);

	/*
	* Parse -w=1 or --width=13
	*/
	static std::pair<std::string, std::string> parse(std::string);
	/*
	* Сheck if the argument is in the input list of arguments
	*/
	bool has(const std::string&);

	/*
	* Сheck if the argument is in the input list of arguments
	*/
	bool has(const char*);

	/*
	* Get arguments 
	*/
	std::vector<std::string> get(const std::string&);

	/*
	* Get arguments
	*/
	std::vector<std::string> get(const char*);
};