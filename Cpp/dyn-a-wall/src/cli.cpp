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

		get_opt_install( opts );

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

	// TODO: I think we can generalise these functions getting "yes or no" answers ...
	auto get_opt_install( Options& opts ) -> void
	{
		string answer;
		while ( true ) {
			print( "Install the wallpaper? " );

			answer.clear();
			getline( cin, answer );

			// Make it lowercase.
			transform( answer.begin(), answer.end(), answer.begin(),
			           []( unsigned char c ) { return tolower( c ); } );

			auto is_a_yes = []( string_view s ) {
				return s == "y" or s == "yes" or s == "definitely" or s == "sure";
			};

			auto is_a_no = []( string_view s ) {
				return s == "n" or s == "no" or s == "nop" or s == "no way jose";
			};

			if ( is_a_yes( answer ) ) {
				opts.install( true );
				break;
			} else if ( is_a_no( answer ) ) {
				// Default is already false.
				break;
			} else {
				println( "Try again ..." );
			}
		}

		println( "-> install: {}", opts.install() ? "yes" : "no" );
	}

	auto get_opt_copy( Options& opts ) -> void {}

	auto get_opt_recursive_search( Options& opts ) -> void {}

	auto get_opt_transition( Options& opts ) -> void {}

	auto get_opt_overwrite( Options& opts ) -> void {}

	auto get_opt_duration( Options& opts ) -> void {}

	auto get_opt_transition_duration( Options& opts ) -> void {}
}   // namespace cli
