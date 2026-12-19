////////////////
// dyn-a-wall //
////////////////
//
// Create dynamic wallpapers (aka background slide shows) for Gnome Shell.

package main

import (
	"flag"
	"log"
)

func main() {
	// Parse command line arguments and set the program options accordingly.
	// Every option has a default value, so invoking the program without arguments is valid.
	flag.Parse()

	options := get_options()

	// If invoked in interactive mode (with `--interactive`) the user can interact with the CLI
	// and set each option manually instead of passing arguments or flags.
	if options.interactive {
		// If any option was set during invocation (i.e. "debug") we'll keep it.
		// TODO: The "overwrite" option should also be available at runtime.  If the wallpaper
		// exists we should ask for confirmation to overwrite it, write to another location, or
		// cancel the operation.
		options = get_options_interactively(options)
	}

	// We can pass the `--debug` flag to print the current values and exit.
	if options.debug {
		print_options(options)
		return
	}

	// Actually (try to) make the wallpaper.
	// "run" should create the wallpaper with the given options and print a success (or error)
	// message with relevant information (i.e. where were the files saved or why it failed).
	err := run(options)
	if err != nil {
		log.Fatalf("Oops! -> %s\n", err)
	}
}
