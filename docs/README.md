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

---

Made with 💜 by humans.
