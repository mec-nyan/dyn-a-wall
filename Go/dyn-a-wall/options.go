package main

import (
	"bufio"
	"flag"
	"fmt"
	"os"
	"strconv"
	"strings"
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

// Good flag/argument names are hard.  Short names are harder!
// I prefer readability over "less typing".  The preferred way to use the program is through the
// interactive CLI, but the tool can be used fully by passing zero or more arguments and/or flags.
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

	interactive = flag.Bool("cli", default_interactive, "Run in interactive mode.")

	debug = flag.Bool("debug", default_debug, "Print options values.")
)

// NOTE: This function should be called only after calling "flag.Parse" in "main".
// It populates an Options object with the options set during invocation or their default values.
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

// This function will be called in "main" if the user invokes the program in interactive mode.
func get_options_interactively(opts Options) Options {

	// NOTE: This works, but I'll be happier if prompts, colours, formatting, etc. could be handled
	// by its own functions or module.

	fmt.Println("Let's setup your dynamic wallpaper!\n" +
		"\x1b[34mHint: \x1b[3;39mLeave it blank to accept the default value.\x1b[0m")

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

//////////////
// Internal //
//////////////

// These functions are used internally by the program.

func get_option_name(scanner *bufio.Scanner) string {

	prompt("Give this wallpaper a distinct name.", "", default_name)

	var new_name string

	for {
		scanner.Scan()
		new_name = scanner.Text()
		if is_a_valid_name(new_name) {
			break
		}
		fmt.Print(Oops("name", new_name))
	}

	if new_name == "" {
		return default_name
	}

	return new_name
}

func get_option_directory(scanner *bufio.Scanner) string {

	prompt("Where should we look for images?", "", "current directory")

	scanner.Scan()
	img_dir := scanner.Text()

	if img_dir == "" {
		return default_directory
	}

	return img_dir
}

func get_option_image_duration(scanner *bufio.Scanner) int {
	prompt("How long should we wait between transitions?",

		`You can use hours, minutes or seconds by adding an 'h', 'm', or 's' suffix.
Examples:
    2h (two hours)
    5m (five minutes)
    300s (also five minutes, but in seconds)`, as_time(default_duration))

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
		fmt.Print(Oops("duration", text))
	}
}

func get_option_copy(scanner *bufio.Scanner) bool {
	prompt(
		"Copy the images to the wallpaper directory?",
		`Selecting "no" avoid unnecessary duplication of files, but if you later move or
delete some images you will have to fix or remake the wallpaper.`,
		"don't copy")

	for {
		scanner.Scan()
		text := scanner.Text()
		if text == "" {
			return default_copy
		}
		copy, err := get_booleaan(text)
		if err == nil {
			return copy
		}
		fmt.Print(Oops("copy", text))
	}
}

func get_option_install(scanner *bufio.Scanner) bool {
	prompt(
		"Do you wish to install the wallpaper?",
		`If you choose to install the wallpaper (recommended), the files will be created
in the installation directory directly.  Otherwise, we'll create a local copy in
the current directory for later use.`,
		"don't install")

	for {
		scanner.Scan()
		text := scanner.Text()
		if text == "" {
			return default_copy
		}
		copy, err := get_booleaan(text)
		if err == nil {
			return copy
		}
		fmt.Print(Oops("install", text))
	}
}

func get_option_transition(scanner *bufio.Scanner) bool {
	prompt("Apply a transition between images?", "", "no")

	for {
		scanner.Scan()
		text := scanner.Text()
		if text == "" {
			return default_copy
		}
		copy, err := get_booleaan(text)
		if err == nil {
			return copy
		}
		fmt.Print(Oops("transition", text))
	}
}

func get_option_transition_duration(scanner *bufio.Scanner) int {
	prompt(
		"How long should the transition last?",
		`You can use hours, minutes or seconds by adding an 'h', 'm', or 's' suffix.
Examples:
    2h (two hours)
    5m (five minutes)
    300s (also five minutes, but in seconds)`,
		as_time(default_transition_duration))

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
		fmt.Print(Oops("transition duration", text))
	}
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

func as_time(seconds int) string {

	minutes := seconds / 60
	hours := minutes / 60

	minutes %= 60
	seconds %= 60

	var time string

	if hours > 0 {
		time += fmt.Sprintf("%dh", hours)
	}

	if minutes > 0 {
		if time != "" {
			time += " "
		}
		time += fmt.Sprintf("%dm", minutes)
	}

	if seconds > 0 {
		if time != "" {
			time += " "
		}
		time += fmt.Sprintf("%ds", seconds)
	}

	return time
}

// title and default_ are mandatory.  help is optional.
func prompt(title, help, default_ string) {

	if title == "" {
		panic("'title' cannot be empty!")
	}

	if default_ == "" {
		panic("A default value is required.")
	}

	if help != "" {
		help = "\n" + help + "\n"
	}

	prompt := fmt.Sprintf(`
• %s
%s
  (default: %s): `, title, help, default_)

	fmt.Print(prompt)
}

func Oops(arg, val string) string {
	return fmt.Sprintf("== Sorry! \"%s\" doesn't work for \"%s\".\nTry again: ", val, arg)
}

func get_booleaan(text string) (bool, error) {
	yes := map[string]bool{
		"y":         true,
		"yes":       true,
		"yep":       true,
		"t":         true,
		"true":      true,
		"certainly": true,
	}
	no := map[string]bool{
		"n":           false,
		"no":          false,
		"nop":         false,
		"f":           false,
		"false":       false,
		"no way jose": false,
	}

	text_lower := strings.ToLower(text)

	if val, ok := yes[text_lower]; ok {
		return val, nil
	}

	if val, ok := no[text_lower]; ok {
		return val, nil
	}

	return false, fmt.Errorf("invalid boolean expression: %s", text)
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
