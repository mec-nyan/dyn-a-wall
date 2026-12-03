// CLI mode.
#include "options.hpp"
#include <iostream>
#include <print>


namespace cli
{
	auto run() -> int
	{
		using namespace std;
		using namespace options;

		// Basic CLI mode without too much control on the terminal.
		// TODO: Use termios/notcurses or something to provide a better CLI experience.

		// Options is default constructed with default, usable values.
		Options opts;

		// Set wallpaper name.
		print( "Wallpaper name (default is \"{}\"): ", opts.name() );

		string answer;
		getline( cin, answer );

		if ( answer != "" ) {
			opts.name( answer );
		}

		println( "-> name set to \"{}\"", opts.name() );

		// Set images directory.
		answer.clear();

		print( "Images directory (default is \"{}\"): ", opts.img_dir() );

		getline( cin, answer );

		if ( answer != "" ) {
			opts.img_dir( answer );
		}

		println( "-> images directory is \"{}\"", opts.img_dir() );


		return 1;
	}
}   // namespace cli
