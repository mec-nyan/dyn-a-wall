#pragma once

#include <expected>
#include <ostream>
#include <string>


namespace options
{
	// The necessary options to create a dynamic wallpaper.
	// Every option has a valid default value.
	class Options
	{
	private:
		bool        _cli { false };
		std::string _name { "dynawall" };
		std::string _img_dir { "." };
		bool        _install { false };
		bool        _copy { false };
		bool        _recursive_search { false };
		bool        _transition { false };
		bool        _overwrite { false };
		unsigned    _duration { 300 };
		unsigned    _transition_duration { 2 };

	public:
		// Empty constructor with default options.  Since every option is, well, "optional" (hence
		// the name ...) I've provided chaining methods instead of lots of overloaded constructors.
		Options() {}

		~Options() {}

		// TODO: Do we really need to return a reference?  Actually we're not 'building' the
		// object.
		auto cli( bool cli ) -> Options&;
		auto name( std::string name ) -> Options&;
		auto img_dir( std::string img_dir ) -> Options&;
		auto install( bool install ) -> Options&;
		auto copy( bool copy ) -> Options&;
		auto recursive_search( bool recursive ) -> Options&;
		auto transition( bool transition ) -> Options&;
		auto overwrite( bool overwrite ) -> Options&;
		auto duration( unsigned duration ) -> Options&;
		auto transition_duration( unsigned transition_duration ) -> Options&;

		auto cli() const -> bool;
		auto name() const -> std::string;
		auto img_dir() const -> std::string;
		auto install() const -> bool;
		auto copy() const -> bool;
		auto recursive_search() const -> bool;
		auto transition() const -> bool;
		auto overwrite() const -> bool;
		auto duration() const -> unsigned;
		auto transition_duration() const -> unsigned;
	};

	// Parse the command line arguments (if any) and return Options or an Error in case of invalid
	// invocation.  All command line arguments are optional.  Sane defaults are provided.
	auto get_cli_opts( int argc, char* argv[] ) -> std::expected<Options, std::string>;

	auto operator<<( std::ostream& os, const Options& opts ) -> std::ostream&;
}   // namespace options
