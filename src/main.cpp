#include "puzzler/tango.hpp"

int main() {
    using namespace puzzler;
    using enum TangoSign;
    using enum TangoConstraint;

    // Tango No. 478, "Pyramids"
    constexpr Tango::Grid grid{{
        {Blank, Blank, Sun, Blank, Blank, Blank},
        {Blank, Moon, Sun, Sun, Blank, Blank},
        {Sun, Moon, Moon, Sun, Moon, Blank},
        {Blank, Blank, Blank, Blank, Blank, Blank},
        {Blank, Blank, Blank, Blank, Blank, Blank},
        {Blank, Blank, Blank, Blank, Blank, Blank}
    }};

    // Brace elision
    constexpr Tango::ConstraintGridLR cglr{
        None, None, None, None, None,
        None, None, None, None, None,
        None, None, None, None, None,
        None, Opposite, None, None, Same,
        None, None, None, None, None,
        None, None, None, None, None,
    };

    constexpr Tango::ConstraintGridTB cgtb{
        None, None, None, None, None, None,
        None, None, None, None, None, None,
        None, None, None, None, None, None,
        None, None, Opposite, Opposite, Opposite, None,
        None, None, None, Opposite, None, None,
    };

    constexpr Tango puzzle{grid, cglr, cgtb};

    std::cout << "Initial puzzle:\n";
    std::cout << puzzle << '\n';

    constexpr Tango solved = Tango::solve(puzzle);
    if (solved.isSolved()) {
        std::cout << "Solved puzzle:\n";
        std::cout << solved;
    } else {
        std::cout << "No solution found!\n";
    }

    return 0;
}
