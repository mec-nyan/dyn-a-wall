package main

import (
	"os"
	"path/filepath"
)

// Create these files on the corresponding directory (i.e. under "~/.local/" to install the
// wallpaper or under "." to just create the files).
//
// share/
// ├── backgrounds
// │   └── dynawall
// │       └── dynawall_slide_show.xml
// └── gnome-background-properties
//     └── dynawall_wallpaper.xml

// NOTE: On naming convention here.  These names seem a bit "too much" i.e. why did I use
// "slide_show_file_name" and not just "slide_show"?  Well, the thing is, for each file I need these
// things:
//     - Directory name.
//     - Absolute directory name (path).
//     - File name.
//     - Absolute file name (path).
//     - File contents.
//     - Actual file descriptor (to write to).
//
// And we can't reuse "path" because we need the slide show path to be included in the wallpaper
// file.  Hence the detailed names for each of those items.

const (
	default_install_dir    string = ".local"
	shared_dir_name        string = "share"
	wallpaper_dir_name     string = "gnome-background-properties"
	backgrounds_dir_name   string = "backgrounds"
	wallpaper_file_suffix  string = "_wallpaper.xml"
	slide_show_file_suffix string = "_slide_show.xml"
)

func make_files(options Options, images []string) error {
	var install_dir string
	if options.install {
		home_dir, err := os.UserHomeDir()
		if err != nil {
			return err
		}
		install_dir = filepath.Join(home_dir, default_install_dir)

	} else {
		cwd, err := os.Getwd()
		if err != nil {
			return err
		}
		install_dir = cwd
	}

	base_dir := filepath.Join(install_dir, shared_dir_name)

	// Ensure the directories exist or create them.
	wallpaper_dir_path, slide_show_dir_path, err := make_directories(base_dir, options.name)
	if err != nil {
		return err
	}

	// Make slide show description file.
	slide_show_file_path, err := write_slide_show(options.name, slide_show_dir_path, images)
	if err != nil {
		return err
	}

	// Make wallpaper file.
	err = write_wallpaper(options.name, wallpaper_dir_path, slide_show_file_path)
	if err != nil {
		return err
	}

	return nil
}

func make_wallpaper_dir(base_dir string) (string, error) {
	wallpaper_dir_path := filepath.Join(base_dir, wallpaper_dir_name)
	err := os.MkdirAll(wallpaper_dir_path, 0755)
	if err != nil {
		return "", err
	}

	return wallpaper_dir_path, nil
}

func make_slide_show_dir(base_dir string, wallpaper_name string) (string, error) {
	slide_show_dir_path := filepath.Join(base_dir, backgrounds_dir_name, wallpaper_name)
	err := os.MkdirAll(slide_show_dir_path, 0755)
	if err != nil {
		return "", err
	}

	return slide_show_dir_path, nil
}

func make_directories(base_dir string, wallpaper_name string) (
	wallpaper_dir_path, slide_show_dir_path string, err error) {

	wallpaper_dir_path, err = make_wallpaper_dir(base_dir)
	if err != nil {
		return "", "", err
	}

	slide_show_dir_path, err = make_slide_show_dir(base_dir, wallpaper_name)
	if err != nil {
		return "", "", err
	}

	return
}

func write_slide_show(wallpaper_name, slide_show_dir_path string, images []string) (string, error) {
	// Make the slide show description file.  It should not exist.
	slide_show_file_path := filepath.Join(slide_show_dir_path, wallpaper_name+slide_show_file_suffix)
	slide_show_file, err := os.OpenFile(slide_show_file_path, os.O_WRONLY|os.O_CREATE|os.O_EXCL, 0644)
	if err != nil {
		return "", err
	}

	slide_show_xml := make_slide_show_description(images)

	_, err = slide_show_file.WriteString(slide_show_xml)
	if err != nil {
		return "", err
	}

	if err = slide_show_file.Close(); err != nil {
		return "", err
	}

	return slide_show_file_path, nil
}

func write_wallpaper(wallpaper_name, wallpaper_dir_path, slide_show_file_path string) error {
	// Make the wallpaper file.  It should not exist.
	// TODO: If the file exist, check if it contains a section to the slide show.  If not, append a
	// new section for this slide show.
	wallpaper_file_path := filepath.Join(wallpaper_dir_path, wallpaper_name+wallpaper_file_suffix)
	wallpaper_file, err := os.OpenFile(wallpaper_file_path, os.O_WRONLY|os.O_CREATE|os.O_EXCL, 0644)
	if err != nil {
		return err
	}

	wallpaper_xml := make_wallpaper_xml(slide_show_file_path)

	_, err = wallpaper_file.WriteString(wallpaper_xml)
	if err != nil {
		return err
	}

	if err = wallpaper_file.Close(); err != nil {
		return err
	}

	return nil
}
