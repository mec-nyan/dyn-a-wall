#include "options.hpp"
#include "errors.hpp"

using namespace errors;


namespace options
{
	auto Options::name( std::string name ) -> Options&
	{
		_name = name;
		return *this;
	}

	auto Options::img_dir( std::string img_dir ) -> Options&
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

	auto Options::name() const -> std::string
	{
		return _name;
	}

	auto Options::img_dir() const -> std::string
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

	auto get_cli_opts( int argc, char* argv[] ) -> std::expected<Options, std::string>
	{
		throw Error::Not_implemented;
	}

	auto operator<<( std::ostream& os, const Options& opts ) -> std::ostream&
	{
		return os << "Options:" << "\n- Name: " << opts.name()
		          << "\n- Images directory: " << opts.img_dir() << "\n- Install: " << std::boolalpha
		          << opts.install() << "\n- Copy: " << opts.copy()
		          << "\n- Recursive: " << opts.recursive_search()
		          << "\n- Overwrite: " << opts.overwrite()
		          << "\n- Image duration: " << opts.duration()
		          << "\n- Transition: " << opts.transition()
		          << "\n- Transition duration: " << opts.transition_duration() << "\n";
	}
}   // namespace options
