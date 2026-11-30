# dyn-a-wall

Create dynamic wallpapers (aka background slide shows) for **Gnome Shell**

> This README documents the program structure and design as a learning process.  This project exists
> not only to make awesome background slide shows for **The Shell** but also (and first of all) to
> serve as an example program for practising programming techniques and languages in a real world
> application with a relatively simple problem and minimal constraints.


# The problem

## In a nutshell

You have a bunch of images somewhere in your computer, and you want to set them as a wallpaper,
changing image let's say every 10 minutes or so.  Simple!

> Details I've intentionally left out: you're on some **GNU+Linux** distro and using **Gnome Shell**
> as your graphical shell.

## So how can we do it?

Fortunately, *The Shell* supports this feature by describing the slide show in XML format and
referencing to this slide show file in an XML wallpaper file.  In previous versions of
**gnome-backgrounds** there were some *time-of-day* wallpapers that worked that way.  I've used
those wallpapers as an example to create my own slide shows.  This program just tries to automate
the creation of the files and the installation of the wallpaper(s).

So, we need to:

- Get the desired set of images.
- Make the slide show description XML file with references to those images.
  - (references == absolute paths)
  - We set each image duration here.
  - We can also choose to apply a transition between the images.
    - In which case we can set the duration (and type?) of the transition.
- Make the background XML file linking to the slide show/wallpaper.

If we choose to install the wallpaper, we'll need to

- Put the slide show XML file on `~/.local/share/backgrounds/[wallpaper_name]/slide_show.xml`, and
- Place the wallpaper XML ifle on `~/.local/share/gnome-backgrounds-properties/wallpaper.xml`.

We should end up with something like this:

_(example: [dynawall_slide_show.xml](./examples/share/backgrounds/dynawall/dynawall_slide_show.xml))_

```xml
<?xml version="1.0" encoding="UTF-8"?>
<background>
	<starttime>
		<year>2001</year>
		<month>01</month>
		<day>01</day>
		<hour>00</hour>
		<minute>00</minute>
		<second>00</second>
	</starttime>

	<static>
		<duration>600.0</duration>
		<file>/home/me/images/img1.png</file>
	</static>

	<transition>
		<duration>1.0</duration>
		<from>/home/me/images/img1.png</from>
		<to>/home/me/images/img2.png</to>
	</transition>

    <!-- etc ... -->

</background>
```

_(example:
[dynawall_wallpaper.xml](./examples/share/gnome-background-properties/dynawall_wallpaper.xml))_

```xml
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE wallpaper SYSTEM "gnome-wp-list.dtd">
<wallpapers>
	<!-- <wallpapers> can contain several <wallpaper> entries. -->
	<wallpaper deleted="false">
		<name>Dynawall</name>
		<filename>/home/me/.local/share/backgrounds/dynawall/dynawall_slide_show.xml</filename>
		<options>zoom</options>
		<pcolor>#ffffff</pcolor>
		<scolor>#000000</scolor>
	</wallpaper>
</wallpapers>
```

You can find the example files along with the required directory structure [here](./examples/share)

> NOTE: `slide_show.xml` and `wallpaper.xml` are just example file names.  We'll add the ability to
> customise these names in order to allow the creation of several, different slide shows.

## User options

I think that the program should be flexible enough to let me set i.e. the image duration or whether
to install or not, etc.  And at the same time, provide sane default in each case.

These are the possible options:

- Name of the wallpaper.  Give it a name so we can create several slide shows that won't conflict
  with each other and we can select which one to use in Gnome Settings (these slide shows will
  appear in the background selection screen yeah!).
- Images directory (where to find the images).
- Image duration, in seconds.
  - Nice to have: we can accept arguments for seconds, minutes, hours, etc.
- Use transition.  In which case:
  - Transition duration, in seconds.
    - Also, we can accept other time units.
- Copy images.  If we want to create a wallpaper that won't change if we rename/delete/move some of
  the original images, we can copy them to the wallpaper's directory.  The preferred option is just
  to link to the original images (no duplication).
- Install the wallpaper or create it locally (let's say, in the current directory) for later use.

For each option there's a valid default:

- Name: "dynawall"
- Images directory: "."
- Duration: 5 minutes
- Transition: No
- Transition duration: 2 seconds [^1]
- Copy: Link [^2]
- Install: No (create locally)

> _Nice to have: Look for images recursively from the selected directory.  Dialogue to select
> between the images in the list._

## What can possibly go wrong?

Or the Error Handling Dilemma.

You may be thinking _"This is such a simple script.  What can possibly go wrong?"_  A lot of stuff,
my friend.  A lot!

We may not need to manage the complexity of memory management, concurrency or 💩 like that.  But
believe me when I tell you that, even in a simple program like this one, a lot of stuff can go
wrong.  Let's tackle them one by one.

- The are no images on the selected directory.
- Wrong command line arguments, options or flags:
  - Non-existent flag(s): probably a typo i.e. `--instal` (did you spot it?)
  - Wrong values: `--duration true`[^3]
    - A particular an important case: invalid directory (path)!
    - The name is not valid (invalid characters??? Bad taste?)
      - i.e. the user can pass `--name my/cool/name` which will break our little program 😝
  - Wrong format: `--duration=100` (if we don't support that format)
  - Other error parsing command line arguments [^4]
- We fail to open or create the required directory tree (unlikely, but no impossible).
- A wallpaper or slide show with the same name already exists.  In which case:
  - For now, abort.
  - Optimally:
    - Check if it is exactly the same.  Otherwise, ask for a new name and append to the wallpaper
      file.
- We can fail to open or create the files.
- We can fail to copy the images (if "copy" is set to true).
- We can fail to write or close one of the files.
  - Should we clean up after us?  There will be residual files lingering around?
- Maybe other 💩 ...

Those are expected errors and can _(and must)_ be handled properly.  To be honest, if this was a
program that I will only use myself, there's no need for that.  I'll just make sure to use my
program properly.  But if we want to share with other people, error handling becomes important.

## A possible flow

Based on what we've established earlier, here's the possible flow of the program.

![flow chart](./images/dynawall_flow.png)



[^1]: Why _transition-duration_ when the default is _no transition_?  Well, my dear friend.  The user may choose to _use transitions_ (i.e. passing the `--with-transition` flag (no, this is not a real flag (maybe)))) without passing a value for the transition duration.  Defaults are important!

[^2]: We're not creating symlinks.  Just using the images' absolute path.

[^3]: Not real flags or options!  Those just serve as examples.  Command line arguments,flags and options will be set on the **real** program.

[^4]: Command line arguments may be part of a first approach.  A later version can replace thosewith a small TUI/CLI selection-based settings (or we can keep both).


Made with 💜 by humans.
