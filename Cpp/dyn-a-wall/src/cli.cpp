// CLI mode.
#include "options.hpp"
#include <iostream>
#include <print>


namespace cli
{
	using namespace std;
	using namespace options;

	// Private functions (not defined in the header file).
	auto get_opt_name( Options& ) -> void;
	auto get_opt_img_dir( Options& opts ) -> void;
	auto get_opt_install( Options& opts ) -> void;
	auto get_opt_copy( Options& opts ) -> void;
	auto get_opt_recursive_search( Options& opts ) -> void;
	auto get_opt_transition( Options& opts ) -> void;
	auto get_opt_overwrite( Options& opts ) -> void;
	auto get_opt_duration( Options& opts ) -> void;
	auto get_opt_transition_duration( Options& opts ) -> void;

	auto run() -> int
	{

		// Basic CLI mode without too much control on the terminal.
		// TODO: Use termios/notcurses or something to provide a better CLI experience.

		// Options is default constructed with default, usable values.
		Options opts;

		// TODO: Implement some validation on each stage ...
		get_opt_name( opts );

		get_opt_img_dir( opts );

		return 1;
	}

	auto is_a_valid_name( string_view name ) -> bool
	{
		// TODO: Implement validation (if needed).
		return name != "some sh*tty name";
	}

	auto get_opt_name( Options& opts ) -> void
	{
		string answer;
		while ( true ) {

			// Set wallpaper name.
			print( "Wallpaper name (default is \"{}\"): ", opts.name() );

			answer.clear();
			getline( cin, answer );

			// Use default name.
			if ( answer == "" ) {
				break;
			}

			if ( not is_a_valid_name( answer ) ) {
				println( "Try again ..." );
				continue;
			}

			opts.name( answer );
			break;
		}

		println( "-> name set to \"{}\"", opts.name() );
	}

	auto get_opt_img_dir( Options& opts ) -> void
	{
		string answer;
		while ( true ) {

			// Set the images directory.
			print( "And you say the images can be found on (default is \"{}\"): ", opts.img_dir() );

			answer.clear();
			getline( cin, answer );

			// Use default directory.
			if ( answer == "" ) {
				break;
			}

			// TODO: Should we check for a valid path?
			// Maybe not, it will fail when trying to open the directory.
			// We can signal the error there.

			opts.img_dir( answer );
			break;
		}

		println( "-> images folder set to \"{}\"", opts.img_dir() );
	}

	auto get_opt_install( Options& opts ) -> void {}

	auto get_opt_copy( Options& opts ) -> void {}

	auto get_opt_recursive_search( Options& opts ) -> void {}

	auto get_opt_transition( Options& opts ) -> void {}

	auto get_opt_overwrite( Options& opts ) -> void {}

	auto get_opt_duration( Options& opts ) -> void {}

	auto get_opt_transition_duration( Options& opts ) -> void {}
}   // namespace cli
