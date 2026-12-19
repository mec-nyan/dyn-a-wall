package main

func run(options Options) error {

	// NOTE: Make sure we print a clear error if we couldn't find any images in the desired folder.
	images, err := get_images(options.images_directory)
	if err != nil {
		return err
	}

	// NOTE: I'd like to separate the CLI from the processing.  I.e. the interface should show the
	// progress and present options for the user and the process should communicate with the
	// interface.  For example, if the wallpaper already exists, the process should send a "message"
	// and the CLI can choose to prompt the user for an action (overwrite, write to a different
	// location, rename, abort), etc.
	//
	// I want to support two modes: a simple command with options via arguments and flags, and an
	// interactive CLI.  The interactive mode is activated by passing the `--cli` flag.  In CLI
	// mode, the user should be presented with messages (help, info) and prompts if any action or
	// correction is possible (i.e. the image selection dialogue).  In command mode, we use the
	// options provided during invocation and print a success or error message non-interactively.
	// If an error occurred, the error message should contain a suggestion (i.e. if the file exists,
	// suggest using a different name or selecting the "overwrite" options).
	err = make_files(options, images)
	if err != nil {
		return err
	}

	return nil
}
