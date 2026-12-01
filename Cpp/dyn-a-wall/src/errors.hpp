//
// Temporary error(s) for development.
#pragma once

#include <string>
#include <vector>


namespace errors
{
	enum class Error
	{
		Not_implemented,
		No_images,
		Slide_show_exists,
		Couldnt_open_dir,
		Option_already_set,   // TODO: Which one?
		Invalid_flag,
		Invalid_argument,
		That_number_is_too_big,
	};

	using namespace std;

	const vector<string> error_strings {
		"Not implemented.",           "No images found.",
		"Slide show already exists.", "Couldn't open directory.",
		"Option already set.",        "Invalid flag.",
		"Invalid argument.",          "That number is too f**king big, dude!",
	};
}   // namespace errors
