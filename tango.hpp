#pragma once

#include <array>
#include <iostream>

namespace puzzler {

enum class TangoSign { Blank, Sun, Moon };

enum class TangoConstraint { None, Same, Opposite };

template<int m, int n = m>
    requires(m > 0 && n > 0 && m % 2 == 0 && n % 2 == 0)
class BasicTango {
public:
    using Grid = std::array<std::array<TangoSign, n>, m>;
    using ConstraintGridLR = std::array<std::array<TangoConstraint, n - 1>, m>;
    using ConstraintGridTB = std::array<std::array<TangoConstraint, n>, m - 1>;
    using enum TangoSign;
    using enum TangoConstraint;

    constexpr BasicTango(const Grid& g, const ConstraintGridLR& cglr, const ConstraintGridTB& cgtb)
        : grid_(g), cglr_(cglr), cgtb_(cgtb) {}

    constexpr static auto solve(const BasicTango<m, n>& tango) {
        auto t = tango;
        t.applyDeductionRules();
        if (t.isSolved()) {
            return t;
        } else {
            // If not fully solved, try backtracking
            return t.backtrack() ? t : tango;
        }
    }

    constexpr bool isSolved() const {
        for (auto& r : grid_) {
            for (auto c : r) {
                if (c == Blank) {
                    return false;
                }
            }
        }
        return true;
    }

    constexpr bool isValid() const {
        // Check horizontal constraints
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n - 1; ++j) {
                if (auto constraint = constraintR(i, j); constraint != None) {
                    auto left = cell(i, j);
                    auto right = cell(i, j + 1);
                    if (left != Blank && right != Blank) {
                        auto actual = (left == right) ? Same : Opposite;
                        if (actual != constraint) {
                            return false;
                        }
                    }
                }
            }
        }
        // Check vertical constraints
        for (int i = 0; i < m - 1; ++i) {
            for (int j = 0; j < n; ++j) {
                if (auto constraint = constraintB(i, j); constraint != None) {
                    auto top = cell(i, j);
                    auto bottom = cell(i + 1, j);
                    if (top != Blank && bottom != Blank) {
                        auto actual = (top == bottom) ? Same : Opposite;
                        if (actual != constraint) {
                            return false;
                        }
                    }
                }
            }
        }
        // Check consecutive rule
        for (int i = 0; i < m; ++i) {
            int consecutive = 1;
            for (int j = 1; j < n; ++j) {
                if (cell(i, j) != Blank && cell(i, j) == cell(i, j - 1)) {
                    if (++consecutive > HorizontalLimit) {
                        return false;
                    }
                } else {
                    consecutive = 1;
                }
            }
        }

        for (int j = 0; j < n; ++j) {
            int consecutive = 1;
            for (int i = 1; i < m; ++i) {
                if (cell(i, j) != Blank && cell(i, j) == cell(i - 1, j)) {
                    if (++consecutive > VerticalLimit) {
                        return false;
                    }
                } else {
                    consecutive = 1;
                }
            }
        }

        // Check row/column counts
        for (int i = 0; i < m; ++i) {
            int suns = 0, moons = 0;
            for (int j = 0; j < n; ++j) {
                if (cell(i, j) == Sun) {
                    ++suns;
                } else if (cell(i, j) == Moon) {
                    ++moons;
                }
            }
            if (suns > n / 2 || moons > n / 2) {
                return false;
            }
        }

        for (int j = 0; j < n; ++j) {
            int suns = 0, moons = 0;
            for (int i = 0; i < m; ++i) {
                if (cell(i, j) == Sun) {
                    ++suns;
                } else if (cell(i, j) == Moon) {
                    ++moons;
                }
            }
            if (suns > m / 2 || moons > m / 2) {
                return false;
            }
        }

        return true;
    }

    constexpr TangoSign& cell(int i, int j) { return grid_[i][j]; }
    constexpr const TangoSign& cell(int i, int j) const { return grid_[i][j]; }

    constexpr TangoConstraint& constraintL(int i, int j) { return cglr_[i][j - 1]; }
    constexpr const TangoConstraint& constraintL(int i, int j) const { return cglr_[i][j - 1]; }

    constexpr TangoConstraint& constraintR(int i, int j) { return cglr_[i][j]; }
    constexpr const TangoConstraint& constraintR(int i, int j) const { return cglr_[i][j]; }

    constexpr TangoConstraint& constraintT(int i, int j) { return cgtb_[i - 1][j]; }
    constexpr const TangoConstraint& constraintT(int i, int j) const { return cgtb_[i - 1][j]; }

    constexpr TangoConstraint& constraintB(int i, int j) { return cgtb_[i][j]; }
    constexpr const TangoConstraint& constraintB(int i, int j) const { return cgtb_[i][j]; }

private:
    constexpr static int VerticalLimit = 2;
    constexpr static int HorizontalLimit = 2;

    // Apply constraints between adjacent cells
    constexpr bool applyPairConstraints() {
        bool changed = false;
        // Horizontal constraints
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n - 1; ++j) {
                auto constraint = constraintR(i, j);
                if (constraint == None) {
                    continue;
                }
                auto &left = cell(i, j), &right = cell(i, j + 1);
                if (constraint == Same) {
                    if (left != Blank && right == Blank) {
                        right = left;
                        changed = true;
                    } else if (right != Blank && left == Blank) {
                        left = right;
                        changed = true;
                    }
                } else {
                    if (left != Blank && right == Blank) {
                        right = ~left;
                        changed = true;
                    } else if (right != Blank && left == Blank) {
                        left = ~right;
                        changed = true;
                    }
                }
            }
        }
        // Vertical constraints
        for (int i = 0; i < m - 1; ++i) {
            for (int j = 0; j < n; ++j) {
                auto constraint = constraintB(i, j);
                if (constraint == None) {
                    continue;
                }
                auto &top = cell(i, j), &bottom = cell(i + 1, j);
                if (constraint == Same) {
                    if (top != Blank && bottom == Blank) {
                        bottom = top;
                        changed = true;
                    } else if (bottom != Blank && top == Blank) {
                        top = bottom;
                        changed = true;
                    }
                } else {
                    if (top != Blank && bottom == Blank) {
                        bottom = ~top;
                        changed = true;
                    } else if (bottom != Blank && top == Blank) {
                        top = ~bottom;
                        changed = true;
                    }
                }
            }
        }
        return changed;
    }

    // No more than 2 consecutive cells can be the same
    constexpr bool applyConsecutiveRule() {
        bool changed = false;

        // Helper to deduce the third cell in a triplet
        auto deduceTriplet = [&](TangoSign& a, TangoSign& b, TangoSign& c) {
            constexpr TangoSign operator~(TangoSign);
            if (a != Blank && a == b && c == Blank) {
                c = ~a;
                changed = true;
            }
            if (b != Blank && b == c && a == Blank) {
                a = ~b;
                changed = true;
            }
            if (a != Blank && a == c && b == Blank) {
                b = ~a;
                changed = true;
            }
        };

        // Horizontal triplets
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n - 2; ++j) {
                deduceTriplet(cell(i, j), cell(i, j + 1), cell(i, j + 2));
            }
        }
        // Vertical triplets
        for (int i = 0; i < m - 2; ++i) {
            for (int j = 0; j < n; ++j) {
                deduceTriplet(cell(i, j), cell(i + 1, j), cell(i + 2, j));
            }
        }

        return changed;
    }

    // If a row/column already has n/2 of one type, fill remaining blanks with the other
    constexpr bool applyRowColumnCounts() {
        bool changed = false;

        for (int i = 0; i < m; ++i) {
            int suns = 0, moons = 0;
            for (int j = 0; j < n; ++j) {
                auto current = cell(i, j);
                if (current == Sun) {
                    ++suns;
                } else if (current == Moon) {
                    ++moons;
                }
            }
            if (suns == n / 2) {
                for (int j = 0; j < n; ++j) {
                    if (auto& current = cell(i, j); current == Blank) {
                        current = Moon;
                        changed = true;
                    }
                }
            } else if (moons == n / 2) {
                for (int j = 0; j < n; ++j) {
                    if (auto& current = cell(i, j); current == Blank) {
                        current = Sun;
                        changed = true;
                    }
                }
            }
        }

        for (int j = 0; j < n; ++j) {
            int suns = 0, moons = 0;
            for (int i = 0; i < m; ++i) {
                auto current = cell(i, j);
                if (current == Sun)
                    ++suns;
                else if (current == Moon)
                    ++moons;
            }
            if (suns == m / 2) {
                for (int i = 0; i < m; ++i) {
                    if (auto& current = cell(i, j); current == Blank) {
                        current = Moon;
                        changed = true;
                    }
                }
            } else if (moons == m / 2) {
                for (int i = 0; i < m; ++i) {
                    if (auto& current = cell(i, j); current == Blank) {
                        current = Sun;
                        changed = true;
                    }
                }
            }
        }

        return changed;
    }

    // Apply deduction rules until no more progress can be made
    constexpr void applyDeductionRules() {
        while (applyConsecutiveRule() || applyPairConstraints() || applyRowColumnCounts());
    }

    // Backtracking solver for when deduction alone isn't enough
    constexpr bool backtrack() {
        // Find first blank cell
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                auto& current = cell(i, j);
                if (current == Blank) {
                    // Try Sun
                    auto backup = grid_;
                    current = Sun;
                    if (isValid()) {
                        applyDeductionRules();
                        if (isValid() && (isSolved() || backtrack())) {
                            return true;
                        }
                    }
                    // Backtrack and try Moon
                    grid_ = backup;
                    current = Moon;
                    if (isValid()) {
                        applyDeductionRules();
                        if (isValid() && (isSolved() || backtrack())) {
                            return true;
                        }
                    }
                    // Backtrack
                    grid_ = backup;
                    return false;
                }
            }
        }
        return true;
    }

    Grid grid_;
    ConstraintGridLR cglr_;
    ConstraintGridTB cgtb_;
};

using Tango = BasicTango<6>;

inline constexpr TangoSign operator~(TangoSign s) { return s == TangoSign::Sun ? TangoSign::Moon : TangoSign::Sun; }

inline std::ostream& operator<<(std::ostream& os, const TangoSign& s) {
    switch (s) {
        case TangoSign::Blank:
            os << "-";
            break;
        case TangoSign::Sun:
            os << "O";
            break;
        case TangoSign::Moon:
            os << "L";
            break;
    }
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const TangoConstraint& c) {
    switch (c) {
        case TangoConstraint::None:
            os << " ";
            break;
        case TangoConstraint::Same:
            os << "=";
            break;
        case TangoConstraint::Opposite:
            os << "x";
            break;
    }
    return os;
}

template<int m, int n>
inline std::ostream& operator<<(std::ostream& os, const BasicTango<m, n>& tango) {
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            os << tango.cell(i, j);
            if (j < n - 1) {
                os << tango.constraintR(i, j);
            }
        }
        os << '\n';
        if (i < m - 1) {
            for (int j = 0; j < n; ++j) {
                os << tango.constraintB(i, j);
                if (j < n - 1) {
                    os << ' ';
                }
            }
            os << '\n';
        }
    }
    return os;
}

}  // namespace puzzler
