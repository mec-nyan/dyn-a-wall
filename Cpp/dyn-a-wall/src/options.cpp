#include "options.hpp"
#include "errors.hpp"
#include <string>
#include <unordered_map>
#include <variant>


namespace options
{
	using namespace errors;
	using namespace std;

	auto Options::cli( bool cli ) -> Options&
	{
		_cli = cli;
		return *this;
	}

	auto Options::name( string name ) -> Options&
	{
		_name = name;
		return *this;
	}

	auto Options::img_dir( string img_dir ) -> Options&
	{
		_img_dir = img_dir;
		return *this;
	}

	auto Options::install( bool install ) -> Options&
	{
		_install = install;
		return *this;
	}

	auto Options::copy( bool copy ) -> Options&
	{
		_copy = copy;
		return *this;
	}

	auto Options::recursive_search( bool recursive ) -> Options&
	{
		_recursive_search = recursive;
		return *this;
	}

	auto Options::transition( bool transition ) -> Options&
	{
		_transition = transition;
		return *this;
	}

	auto Options::overwrite( bool overwrite ) -> Options&
	{
		_overwrite = overwrite;
		return *this;
	}

	auto Options::duration( unsigned duration ) -> Options&
	{
		_duration = duration;
		return *this;
	}

	auto Options::transition_duration( unsigned transition_duration ) -> Options&
	{
		_transition_duration = transition_duration;
		return *this;
	}

	auto Options::cli() const -> bool
	{
		return _cli;
	}

	auto Options::name() const -> string
	{
		return _name;
	}

	auto Options::img_dir() const -> string
	{
		return _img_dir;
	}

	auto Options::install() const -> bool
	{
		return _install;
	}

	auto Options::copy() const -> bool
	{
		return _copy;
	}

	auto Options::recursive_search() const -> bool
	{
		return _recursive_search;
	}

	auto Options::transition() const -> bool
	{
		return _transition;
	}

	auto Options::overwrite() const -> bool
	{
		return _overwrite;
	}

	auto Options::duration() const -> unsigned
	{
		return _duration;
	}

	auto Options::transition_duration() const -> unsigned
	{
		return _transition_duration;
	}

	enum class AcceptedOptions
	{
		none,
		name,
		img_dir,
		duration,
		transition_duration,
	};

	enum class AcceptedFlags
	{
		cli,
		install,
		copy,
		recursive_search,
		transition,
		overwrite,
	};

	unordered_map<string_view, variant<AcceptedFlags, AcceptedOptions>> cli_opts {
		{"--name",           AcceptedOptions::name               },
		{"-n",               AcceptedOptions::name               },

		{"--folder",         AcceptedOptions::img_dir            },
		{"-f",               AcceptedOptions::img_dir            },

		{"--duration",       AcceptedOptions::duration           },
		{"-d",               AcceptedOptions::duration           },

		{"--trans-duration", AcceptedOptions::transition_duration},
		{"-td",              AcceptedOptions::transition_duration},

		{"--install",        AcceptedFlags::install              },
		{"-i",               AcceptedFlags::install              },

		{"--copy",           AcceptedFlags::copy                 },
		{"-c",               AcceptedFlags::copy                 },

		{"--recursive",      AcceptedFlags::recursive_search     },
		{"-r",               AcceptedFlags::recursive_search     },

		{"--overwrite",      AcceptedFlags::overwrite            },
		{"-o",               AcceptedFlags::overwrite            },

		{"--cli",            AcceptedFlags::cli                  },
	};

	// Parse command line arguments, if any.
	// Options (--option value) should have a valid value.
	// Flags (--flag) should be followed by another flag, option or nothing.
	// Repeated flags are silently discarded.  There are no contradictory flags.
	// Repeated options are errors: options should only be set once.
	auto get_cli_opts( int argc, char* argv[] ) -> expected<Options, string>
	{
		// With default values.
		Options opts;

		// This options can be set only once.
		auto name { false };
		auto directory { false };
		auto duration { false };
		auto transition_duration { false };

		vector<string_view> args( argv + 1, argv + argc );
		string              value;
		auto                next_as { AcceptedOptions::none };

		for ( const auto arg : args ) {
			if ( next_as != AcceptedOptions::none ) {
				// TODO: Validate "arg".
				switch ( next_as ) {
					case AcceptedOptions::name:
						if ( name ) {
							return unexpected( "You can't set the same option twice! (name)" );
						}
						// NOTE: Should .name(...) receive a string_view instead?
						opts.name( arg.data() );
						name = true;
						break;

					case AcceptedOptions::img_dir:
						if ( directory ) {
							return unexpected( "You can't set the same option twice! (directory)" );
						}
						// NOTE: Should .img_dir(...) receive a string_view instead?
						opts.img_dir( arg.data() );
						directory = true;
						break;

					case AcceptedOptions::duration:
						if ( duration ) {
							return unexpected( "You can't set the same option twice! (duration)" );
						}
						try {
							auto value { stoi( arg.data() ) };
							opts.duration( value );
							duration = true;
						}
						catch ( invalid_argument e ) {
							throw Error::Invalid_argument;
						}
						catch ( out_of_range e ) {
							throw Error::That_number_is_too_big;
						}
						break;

					case AcceptedOptions::transition_duration:
						if ( transition_duration ) {
							return unexpected(
								"You can't set the same option twice! (transition-duration)" );
						}
						try {
							auto value { stoi( arg.data() ) };
							opts.transition_duration( value );
							transition_duration = true;
						}
						catch ( invalid_argument e ) {
							return unexpected(
								format( "Invalid transition duration: {}", arg.data() ) );
						}
						catch ( out_of_range e ) {
							return unexpected( "That number seems to be too big!" );
						}
						break;

					default:
						break;
				}
			} else if ( cli_opts.contains( arg ) ) {
				auto current( cli_opts.at( arg ) );

				if ( holds_alternative<AcceptedFlags>( current ) ) {
					auto flag { get<AcceptedFlags>( current ) };
					switch ( flag ) {
						case AcceptedFlags::install:
							opts.install( true );
						case AcceptedFlags::copy:
							opts.copy( true );
						case AcceptedFlags::recursive_search:
							opts.recursive_search( true );
						case AcceptedFlags::transition:
							opts.transition( true );
						case AcceptedFlags::overwrite:
							opts.overwrite( true );
						case AcceptedFlags::cli:
							opts.cli( true );
					}
				} else {
					next_as = get<AcceptedOptions>( current );
				}
			} else {
				return unexpected( format( "Invalid argument: {}", arg.data() ) );
			}
		}

		return opts;
	}

	auto operator<<( ostream& os, const Options& opts ) -> ostream&
	{
		return os << "Options:" << "\n- Name: " << opts.name()
		          << "\n- Images directory: " << opts.img_dir() << "\n- Install: " << boolalpha
		          << opts.install() << "\n- Copy: " << opts.copy()
		          << "\n- Recursive: " << opts.recursive_search()
		          << "\n- Overwrite: " << opts.overwrite()
		          << "\n- Image duration: " << opts.duration()
		          << "\n- Transition: " << opts.transition()
		          << "\n- Transition duration: " << opts.transition_duration() << "\n";
	}
}   // namespace options
