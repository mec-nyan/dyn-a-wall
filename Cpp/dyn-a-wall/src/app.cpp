/*
We need to:
- Parse command line arguments.

- Find the images:
    - In the current or specified directory.
        - Optionally recursive.

- Create two files:
    - [name]-slide-show.xml (on ${prefix}/share/backgrounds/[name]/)
        - This file refers to the images.
    - [name]-wallpaper.xml (on ${prefix}/share/gnome-background-properties/)
        - This file refers to the previous file.

NOTE: When installing the wallpaper the prefix should be "/home/${USER}/.local".

Options:
- Name
- Images directory
- Recursive search
- Install
- Copy the images to the wallpaper directory (default action is don't copy).
- Image duration
- Transition
- Transition duration
- Overwrite

Errors:

- Wallpaper with the same name already exists.
    - Unless the user explicitly chooses to overwrite it.
- No images found.

Flow:

- Make paths/file names.

- Does the wallpaper file exist?
    - No -> Continue
    - Yes:
        - Overwrite?
            - No -> Exit
            - Yes -> Continue

- Does the wallpaper directory exists?
    - No: Continue
    - Yes:
        - Should we overwrite?
            - No:
                - Exit.
            - Yes:
                - Clean up.
                - Continue.

- Are there any images in the selected directory?
    - No -> Exit
    - Yes:
        - Get list of images.

- Make the contents of the slide show file.
- Make the contents of the wallpaper file.

- Open/create the wallpaper file:
    NOTE: This file may already be opened if we opened or created it when checking for
    existence.
    - Error: -> Exit
    - Write contents to file.

- Open/create the slide show file:
    NOTE: This file may already be opened if we opened or created it when checking for
    existence.
    - Error: -> Exit
    - Write contents to file.

- Optionally copy the images to the wallpaper directory.
*/

#include "app.hpp"
#include <algorithm>
#include <print>

using namespace std::literals::string_literals;

namespace app
{
	// Let's try to do some compile driven development, with a more functional approach.
	auto run( int argc, char* argv[] ) -> int
	{
		// Parse command line arguments.
		// Set program options.
		options::Options opts;
		if ( const auto o = get_cli_opts( argc, argv ); o.has_value() )
		{
			opts = *o;
		}
		else
		{
			std::println( "Error: {}", o.error() );
			return 1;
		}


		// Check pre-condition: images exist.
		// Make images list.
		std::vector<std::string_view> images{};
		if ( const auto img = get_images( opts.img_dir() ); img.has_value() )
		{
			images = img.value();
		}
		else
		{
			std::println( "No images found in {}.", opts.img_dir() );
			return 1;
		}


		// Make paths and file names.
		std::string install_dir{};
		if ( const auto id = get_install_dir( opts.install() ); id.has_value() )
		{
			install_dir = id.value();
		}
		else
		{
			std::println( "Error: {}", id.error() );
			return 1;
		}

		auto wallpaper_dir_name{ get_wallpaper_dir_name( install_dir ) };

		auto properties_dir_name{ get_properties_dir_name( install_dir ) };


		// Check pre-conditions: wallpaper directory, wallpaper, slide show.  Overwrite?
		// TODO.


		// Create xml file content.  Checking previous conditions may have opened/created the
		// necessary files.


		// Create wallpaper directories (if needed) and files.  (These may have already been created
		// when checking pre-conditions.)


		// Copy images?


		// Write files.


		// Success message.


		return 0;
	}

	auto get_cli_opts( int argc, char* argv[] ) -> std::expected<options::Options, std::string>
	{
		throw Error::not_implemented;
	}

	auto get_images( std::string_view path ) -> std::optional<std::vector<std::string_view>>
	{
		throw Error::not_implemented;
	}

	auto get_install_dir( bool install ) -> std::expected<std::string, std::string>
	{
		throw Error::not_implemented;
	}

	auto get_wallpaper_dir_name( std::string base ) -> std::string
	{
		throw Error::not_implemented;
	}

	auto get_properties_dir_name( std::string base ) -> std::string
	{
		throw Error::not_implemented;
	}

	auto make_properties_dir( std::filesystem::path dir )
	{
		throw Error::not_implemented;
	}

	auto make_wallpaper_dir( std::filesystem::path dir, bool install )
	{
		throw Error::not_implemented;
	}

	auto make_slide_show( const std::vector<std::string_view>& images, options::Options opts )
		-> std::string
	{
		std::string content = R"(<background>
	<starttime>
		<year>2000</year>
		<month>1</month>
		<day>1</day>
		<hour>00</hour>
		<minute>00</minute>
		<second>00</second>
	</starttime>)";


		for ( auto img : images )
		{
			content += std::format( R"(

	<static>
		<duration>{0}.0</duration>
		<file>{1}</file>
	</static>)",
			                        opts.duration(), img );

			if ( opts.transition() )
			{
				std::string_view next = { [ & ]() {
					if ( img == images.back() )
					{
						return images.front();
					}
					auto next = std::ranges::find( images, img );
					++next;
					return *next;
				}() };

				content += std::format( R"(

	<transition type="overlay">
		<duration>{0}.0</duration>
		<from>{1}</from>
		<to>{2}</to>
	</transition>)",
				                        opts.transition_duration(), img, next );
			}
		}

		content += "\n</background>\n";

		return content;
	}  // namespace app

	auto make_wallpaper( const std::string& path ) -> std::string
	{
		return std::format( R"(<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE wallpapers SYSTEM "gnome-wp-list.dtd">
<wallpapers>
    <wallpaper deleted="false">
        <name>my awesome wallpaper timed</name>
        <filename>{}</filename>
        <options>zoom</options>
        <pcolor>#ffffff</pcolor>
        <scolor>#000000</scolor>
    </wallpaper>
</wallpapers>)",
		                    path );
	}

}  // namespace app
