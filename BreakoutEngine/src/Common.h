#pragma once

#ifdef BREAKOUT_ENGINE_DLL
	#define BREAKOUT_ENGINE_API __declspec(dllexport)
#else
	#define BREAKOUT_ENGINE_API __declspec(dllimport)
#endif