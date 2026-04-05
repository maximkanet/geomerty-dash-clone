#pragma once
#include <string>
#include <fstream>
#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>
#include "game.hpp"
#include "terminal.hpp"
#include "args.hpp"
#ifdef _WIN32
	// Window
	#include <conio.h>
#else
	// nothing
#endif

struct window_config {
	int width = 200;
	int height = 300;
	
	window_config() = default;
	window_config(const std::string);

	/*
	* Load config from file by path
	*/
	void load(const std::string);

	/*
	* Save config to file by path
	*/
	void save(const std::string);
};