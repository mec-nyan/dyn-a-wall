//
// Temporary error(s) for development.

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
	};

	using namespace std;

	const vector<string> error_strings { "Not implemented.", "No images found.",
	                                     "Slide show already exists.", "Couldn't open directory." };
}   // namespace errors
