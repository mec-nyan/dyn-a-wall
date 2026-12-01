#include "app.hpp"
#include "errors.hpp"
#include <print>


auto main( int argc, char* argv[] ) -> int
{
	using namespace errors;

	try {
		app::run( argc, argv );
	}
	catch ( Error e ) {
		if ( e == Error::Not_implemented ) {
			std::println( "Oops! {}", error_strings.at( static_cast<int>( e ) ) );
		}
		return 1;
	}
	catch ( ... ) {
		return 42;
	}

	return 0;
}
