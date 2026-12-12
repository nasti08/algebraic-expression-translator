#include "translator.h"

#include <gtest.h>

#include <sstream>
#include <string>

namespace {

class InspectableTranslator : public Translator {
public:
    explicit InspectableTranslator(const std::string& expr) : Translator(expr) {}

    std::size_t term_count() const { return terms.size(); }
    Term* term_at(std::size_t index) const { return terms[index]; }
    void change_expression(const std::string& expr) { expression = expr; }

    std::string polish_to_text() const {
        std::ostringstream out;
        for (std::size_t i = 0; i < polish_notation.size(); ++i) {
            if (i != 0)
                out << ' ';
            if (polish_notation[i]->get_type() == types::number)
                out << static_cast<const Number*>(polish_notation[i])->get_value();
            else
                out << static_cast<const Operation*>(polish_notation[i])->get_operation();
        }
        return out.str();
    }
};

double evaluate(const std::string& expression) {
    Translator translator(expression);
    return translator.calculate();
}

}

TEST(Translator, parses_expression_into_terms) {
    InspectableTranslator translator("12.5+(2*3)");
    translator.expression_to_terms();

    ASSERT_EQ(7, translator.term_count());
    EXPECT_EQ(types::number, translator.term_at(0)->get_type());
    EXPECT_EQ(types::operation, translator.term_at(1)->get_type());
    EXPECT_EQ(types::open_bracket, translator.term_at(2)->get_type());
    EXPECT_EQ(types::close_bracket, translator.term_at(6)->get_type());
}

TEST(Translator, accepts_correct_brackets) {
    Translator first("2+3");
    Translator second("{2+[3*4]}");

    EXPECT_EQ(0, first.is_bracket_correct());
    EXPECT_EQ(0, second.is_bracket_correct());
}

TEST(Translator, rejects_incorrect_brackets) {
    Translator first("(2+3]");
    Translator second("([2)]");
    Translator third("((2)");

    EXPECT_EQ(1, first.is_bracket_correct());
    EXPECT_EQ(1, second.is_bracket_correct());
    EXPECT_EQ(1, third.is_bracket_correct());
}

TEST(Translator, calculates_four_operations) {
    EXPECT_DOUBLE_EQ(10, evaluate("8+2"));
    EXPECT_DOUBLE_EQ(6, evaluate("8-2"));
    EXPECT_DOUBLE_EQ(16, evaluate("8*2"));
    EXPECT_DOUBLE_EQ(4, evaluate("8/2"));
}

TEST(Translator, respects_priority_and_left_associativity) {
    EXPECT_DOUBLE_EQ(14, evaluate("2+3*4"));
    EXPECT_DOUBLE_EQ(20, evaluate("(2+3)*4"));
    EXPECT_DOUBLE_EQ(2, evaluate("16/4/2"));
    EXPECT_DOUBLE_EQ(3, evaluate("10-5-2"));
}

TEST(Translator, supports_brackets_and_negative_results) {
    EXPECT_DOUBLE_EQ(11, evaluate("{2+[3*(4-1)]}"));
    EXPECT_DOUBLE_EQ(-10, evaluate("(0-5)*2"));
    EXPECT_DOUBLE_EQ(6, evaluate("8-(3-1)"));
}

TEST(Translator, accepts_decimal_separators_and_whitespace) {
    EXPECT_DOUBLE_EQ(1.75, evaluate("0,5 + 1.25"));
    EXPECT_DOUBLE_EQ(14, evaluate(" 2 +\n3 * 4 "));
}

TEST(Translator, creates_polish_notation) {
    InspectableTranslator translator("2+3*4");
    translator.expression_to_terms();
    translator.to_polish_notation();

    EXPECT_EQ("2 3 4 * +", translator.polish_to_text());
}

TEST(Translator, rejects_unknown_characters_and_bad_numbers) {
    const char* expressions[] = {"a+2", "2^3", ".5", "1.", "1.2.3"};

    for (const char* expression : expressions) {
        SCOPED_TRACE(expression);
        EXPECT_THROW(evaluate(expression), std::invalid_argument);
    }
}

TEST(Translator, rejects_incorrect_syntax) {
    const char* expressions[] = {
        "", "()", "2++3", "2 3", "2+", "-2", "2*(-3)", "(2+3]"
    };

    for (const char* expression : expressions) {
        SCOPED_TRACE(expression);
        EXPECT_THROW(evaluate(expression), std::invalid_argument);
    }
}

TEST(Translator, detects_division_by_zero_and_can_be_reused) {
    InspectableTranslator translator("1/0");
    EXPECT_THROW(translator.calculate(), std::domain_error);

    translator.change_expression("6/2");
    EXPECT_DOUBLE_EQ(3, translator.calculate());
}
