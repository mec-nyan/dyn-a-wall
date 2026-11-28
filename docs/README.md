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

[^1] Why _transition-duration_ when the default is _no transition_?  Well, my dear friend.  
The user may choose to _use transitions_ (i.e. passing the `--with-transition` flag)  
without passing a value for the transition duration.  Defaults are important!

[^2] We're not creating symlinks.  Just using the images' absolute path.


---

Made with 💜 by humans.
