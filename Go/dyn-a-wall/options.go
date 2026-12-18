package main

import (
	"bufio"
	"flag"
	"fmt"
	"os"
	"strconv"
	"unicode"
)

const (
	default_name                string = "dynawall"
	default_directory           string = "."
	default_duration            int    = 600
	default_copy                bool   = false
	default_install             bool   = false
	default_overwrite           bool   = false
	default_transition          bool   = false
	default_transition_duration int    = 2
	default_interactive         bool   = false
	default_debug               bool   = false
)

type Options struct {
	name                string
	images_directory    string
	image_duration      int
	copy                bool
	install             bool
	overwrite           bool
	transition          bool
	transition_duration int
	interactive         bool
	debug               bool
}

// Don't worry about the flag names, they're just temporary.  I'll provide a nice CLI to select the
// options.
var (
	name = flag.String("name", default_name, "Wallpaper name.")

	images_directory = flag.String("directory", default_directory, "Images directory.")

	image_duration = flag.Int("time", default_duration, "Image duration in seconds.")

	make_copies = flag.Bool("copy", default_copy, "Copy images to slide show directory.")

	install = flag.Bool("install", default_install, "Install the wallpaper.")

	overwrite = flag.Bool("overwrite", default_overwrite,
		"Overwrite existing wallpaper with the same name.")

	transition = flag.Bool("transition", default_transition, "Apply transitions between images.")

	transition_duration = flag.Int("transition-time", default_transition_duration,
		"Transition duration in seconds.")

	interactive = flag.Bool("interactive", default_interactive, "Run in interactive mode.")

	debug = flag.Bool("debug", default_debug, "Print options values.")
)

func init() {
	flag.Parse()
}

func get_options() Options {
	return Options{
		name:                *name,
		images_directory:    *images_directory,
		image_duration:      *image_duration,
		copy:                *make_copies,
		install:             *install,
		overwrite:           *overwrite,
		transition:          *transition,
		transition_duration: *transition_duration,
		interactive:         *interactive,
		debug:               *debug,
	}
}

func get_options_interactively(opts Options) Options {
	scanner := bufio.NewScanner(os.Stdin)

	opts.name = get_option_name(scanner)
	opts.images_directory = get_option_directory(scanner)
	opts.image_duration = get_option_image_duration(scanner)
	opts.transition = get_option_transition(scanner)
	if opts.transition {
		opts.transition_duration = get_option_transition_duration(scanner)
	}
	opts.copy = get_option_copy(scanner)
	opts.install = get_option_install(scanner)

	return opts
}

func get_option_name(scanner *bufio.Scanner) string {
	fmt.Printf("Give this wallpaper a distinct name.\nLeave it blank to use the default (%s): ",
		default_name)

	var new_name string

	for {
		scanner.Scan()
		new_name = scanner.Text()
		if is_a_valid_name(new_name) {
			break
		}
		fmt.Printf("== Sorry! \"%s\" is not a valid name.\nTry again: ", new_name)
	}

	if new_name == "" {
		return default_name
	}

	return new_name
}

func get_option_directory(scanner *bufio.Scanner) string {
	fmt.Println("Where should we look for images?")
	fmt.Print("(Default is current directory): ")

	scanner.Scan()
	img_dir := scanner.Text()

	if img_dir == "" {
		return default_directory
	}

	return img_dir
}

func get_option_image_duration(scanner *bufio.Scanner) int {
	help := `How long should we wait between transitions?
You can use hours, minutes or seconds by adding an 'h', 'm', or 's' suffix.
Examples:
    2h (two hours)
    5m (five minutes)
    300s (also five minutes, but in seconds)
: `
	fmt.Print(help)

	for {
		scanner.Scan()
		text := scanner.Text()
		if text == "" {
			return default_duration
		}
		seconds, err := get_seconds(text)
		if err == nil {
			return seconds
		}
		fmt.Printf("== Sorry! \"%s\" is not a valid duration.\nTry again: ", text)
	}
}

func get_option_copy(scanner *bufio.Scanner) bool {
	panic("Not implemented!")
}

func get_option_install(scanner *bufio.Scanner) bool {
	panic("Not implemented!")
}

func get_option_transition(scanner *bufio.Scanner) bool {
	panic("Not implemented!")
}

func get_option_transition_duration(scanner *bufio.Scanner) int {
	panic("Not implemented!")
}

func is_a_valid_name(name string) bool {
	// TODO: Better validation, maybe ...
	for _, r := range name {
		// Accept Unicode letters, numbers, underscores and dashes.
		if !(unicode.IsLetter(r) || unicode.IsNumber(r) || r == '_' || r == '-') {
			return false
		}
	}
	return true
}

func get_seconds(time string) (int, error) {
	// We accept digits (0-9) and a suffix (h, m, s) so we know we'll be using only those ASCII
	// characters.

	suffix := time[len(time)-1]

	var multiplier int

	switch suffix {
	case 'h':
		multiplier = 60 * 60
	case 'm':
		multiplier = 60
	case 's':
		multiplier = 1
	default:
		return 0, fmt.Errorf("Invalid suffix: %c", suffix)
	}

	time = time[:len(time)-1]
	seconds, err := strconv.Atoi(time)

	if err != nil {
		return 0, err
	}

	return seconds * multiplier, nil
}

func print_options(options Options) {
	fmt.Printf("Options:\n")
	fmt.Printf("\t- Images directory   : %s\n", options.images_directory)
	fmt.Printf("\t- Image duration     : %ds\n", options.image_duration)
	fmt.Printf("\t- Copy images        : %t\n", options.copy)
	fmt.Printf("\t- Install wallpaper  : %t\n", options.install)
	fmt.Printf("\t- Overwrite          : %t\n", options.overwrite)
	fmt.Printf("\t- With transition    : %t\n", options.transition)
	fmt.Printf("\t- Transition duration: %ds\n", options.transition_duration)
}
