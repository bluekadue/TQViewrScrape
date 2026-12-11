#pragma once

#ifdef scraper
#define scraper_API __declspec(dllexport)
#else
#define scraper_API __declspec(dllimport)
#endif

extern "C" {
	scraper_API int __cdecl scrape(
		const wchar_t* const* paths,
		int path_count,
		const wchar_t* output_zip,
		const wchar_t* metadata_json
	);
}