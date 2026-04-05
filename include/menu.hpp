#include <map>
#include <string>
#include <functional>


class Menu {
	std::map<std::string, const std::function<void()>&> sections;
	std::map <std::string, const std::function<void()>&>::iterator sections_it = sections.begin();
public:
	class iterator {
		using reference = const std::function<void()>&;

		std::map<std::string, const std::function<void()>&>::iterator it;
	public:
		iterator(std::map<std::string, const std::function<void()>&>::iterator it) : it(it) {}
		void operator++() {

		}
		void operator++(int) {

		}
		void operator--() {

		}
		void operator--(int) {

		}
		void operator()() {

		}
	};
	void addSection(std::string title, const std::function<void()>& callback) {
		sections.try_emplace(title, callback);
	}
	void next() {
		sections_it++;
	}
	void prev() {
		sections_it--;
	}
	void invoke() {
		sections_it->second();
	}
};