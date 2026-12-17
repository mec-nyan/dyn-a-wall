// dyn-a-wall
//
// Create dynamic wallpapers (aka background slide shows) for Gnome Shell.
package main

import (
	"log"
)

// Inverse approach ("do it all").  Then extract.  Then test.
// This is a simple program ...
func main() {
	options := get_options()

	if options.interactive {
		// Keep command line options, if any (i.e. "debug", "overwrite", etc).
		options = get_options_interactively(options)
	}

	if options.debug {
		print_options(options)
		return
	}

	err := run(options)
	if err != nil {
		log.Fatalf("Oops! -> %s\n", err)
	}

	println("All done!")
}
