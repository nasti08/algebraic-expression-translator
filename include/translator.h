#ifndef ALGEBRAIC_EXPRESSION_TRANSLATOR_TRANSLATOR_H
#define ALGEBRAIC_EXPRESSION_TRANSLATOR_TRANSLATOR_H

#include <cctype>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>

constexpr std::size_t MAX_VECTOR_SIZE = 100000000;
constexpr std::size_t COEFF = 2;
constexpr double COMPARE_NUM = 0.0000001;

template <typename T>
class Vector {
protected:
    std::size_t sz;
    std::size_t capacity;
    T* pMem;

    static std::size_t checked_size(std::size_t size) {
        if (size == 0)
            throw std::out_of_range("Vector size must be greater than zero");
        if (size > MAX_VECTOR_SIZE)
            throw std::out_of_range("Vector size exceeds the maximum");
        return size;
    }

    static std::size_t expanded_capacity(std::size_t size) {
        if (size > (MAX_VECTOR_SIZE - 1) / COEFF)
            return MAX_VECTOR_SIZE;
        return size * COEFF + 1;
    }

    void reallocate(std::size_t new_capacity) {
        if (new_capacity < sz || new_capacity > MAX_VECTOR_SIZE)
            throw std::out_of_range("Invalid vector capacity");

        T* new_memory = new T[new_capacity]();
        try {
            for (std::size_t i = 0; i < sz; ++i)
                new_memory[i] = pMem[i];
        } catch (...) {
            delete[] new_memory;
            throw;
        }

        delete[] pMem;
        pMem = new_memory;
        capacity = new_capacity;
    }

public:
    explicit Vector(std::size_t size = 0) : sz(0), capacity(0), pMem(nullptr) {
        if (size != 0) {
            sz = checked_size(size);
            capacity = expanded_capacity(sz);
            pMem = new T[capacity]();
        }
    }

    Vector(const Vector& other)
        : sz(other.sz),
          capacity(other.capacity),
          pMem(other.capacity == 0 ? nullptr : new T[other.capacity]()) {
        try {
            for (std::size_t i = 0; i < sz; ++i)
                pMem[i] = other.pMem[i];
        } catch (...) {
            delete[] pMem;
            pMem = nullptr;
            throw;
        }
    }

    Vector(Vector&& other) noexcept
        : sz(other.sz), capacity(other.capacity), pMem(other.pMem) {
        other.sz = 0;
        other.capacity = 0;
        other.pMem = nullptr;
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector copy(other);
            swap(copy);
        }
        return *this;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] pMem;
            sz = other.sz;
            capacity = other.capacity;
            pMem = other.pMem;
            other.sz = 0;
            other.capacity = 0;
            other.pMem = nullptr;
        }
        return *this;
    }

    virtual ~Vector() {
        delete[] pMem;
    }

    void swap(Vector& other) noexcept {
        std::swap(sz, other.sz);
        std::swap(capacity, other.capacity);
        std::swap(pMem, other.pMem);
    }

    void push_back(T value) {
        if (sz == MAX_VECTOR_SIZE)
            throw std::out_of_range("Vector reached its maximum size");
        if (sz == capacity)
            reallocate(expanded_capacity(sz));

        pMem[sz] = std::move(value);
        ++sz;
    }

    void pop_back() {
        if (is_empty())
            throw std::out_of_range("Vector is empty");
        --sz;
        pMem[sz] = T{};
    }

    T& operator[](std::size_t index) {
        if (index >= sz)
            throw std::out_of_range("Vector index is out of range");
        return pMem[index];
    }

    const T& operator[](std::size_t index) const {
        if (index >= sz)
            throw std::out_of_range("Vector index is out of range");
        return pMem[index];
    }

    T& top() {
        if (is_empty())
            throw std::out_of_range("Vector is empty");
        return pMem[sz - 1];
    }

    const T& top() const {
        if (is_empty())
            throw std::out_of_range("Vector is empty");
        return pMem[sz - 1];
    }

    void clear() {
        while (!is_empty())
            pop_back();
    }

    std::size_t size() const noexcept { return sz; }
    std::size_t get_capacity() const noexcept { return capacity; }
    bool is_empty() const noexcept { return sz == 0; }
    bool is_full() const noexcept { return sz == capacity; }
};

template <typename T>
class Stack : public Vector<T> {
public:
    Stack() = default;

    void push(const T& value) {
        this->push_back(value);
    }

    void pop() {
        if (this->is_empty())
            throw std::out_of_range("Stack is empty");
        this->pop_back();
    }

    T& top() {
        if (this->is_empty())
            throw std::out_of_range("Stack is empty");
        return this->pMem[this->sz - 1];
    }

    const T& top() const {
        if (this->is_empty())
            throw std::out_of_range("Stack is empty");
        return this->pMem[this->sz - 1];
    }
};

template <typename T>
class Queue {
protected:
    Vector<T> data;
    std::size_t head;
    std::size_t tail;
    std::size_t count;

    static std::size_t checked_capacity(std::size_t capacity) {
        if (capacity == 0 || capacity > MAX_VECTOR_SIZE)
            throw std::invalid_argument("Invalid queue capacity");
        return capacity;
    }

public:
    explicit Queue(std::size_t max_size = 100)
        : data(checked_capacity(max_size)), head(0), tail(0), count(0) {}

    void push(const T& value) {
        if (is_full())
            throw std::overflow_error("Queue is full");

        data[tail] = value;
        tail = (tail + 1) % data.size();
        ++count;
    }

    void pop() {
        if (is_empty())
            throw std::out_of_range("Queue is empty");

        data[head] = T{};
        head = (head + 1) % data.size();
        --count;
        if (count == 0) {
            head = 0;
            tail = 0;
        }
    }

    T& front() {
        if (is_empty())
            throw std::out_of_range("Queue is empty");
        return data[head];
    }

    const T& front() const {
        if (is_empty())
            throw std::out_of_range("Queue is empty");
        return data[head];
    }

    void clear() {
        while (!is_empty())
            pop();
    }

    std::size_t size() const noexcept { return count; }
    std::size_t get_capacity() const noexcept { return data.size(); }
    bool is_empty() const noexcept { return count == 0; }
    bool is_full() const noexcept { return count == data.size(); }
};

template <typename T>
using CircularQueue = Queue<T>;

template <typename T>
class TwoStackQueue {
protected:
    Stack<T> input;
    Stack<T> output;
    std::size_t capacity;

    static std::size_t checked_capacity(std::size_t value) {
        if (value == 0 || value > MAX_VECTOR_SIZE)
            throw std::invalid_argument("Invalid queue capacity");
        return value;
    }

    void transfer() {
        if (!output.is_empty())
            return;
        while (!input.is_empty()) {
            output.push(input.top());
            input.pop();
        }
    }

public:
    explicit TwoStackQueue(std::size_t max_size = 100)
        : capacity(checked_capacity(max_size)) {}

    void push(const T& value) {
        if (is_full())
            throw std::overflow_error("Queue is full");
        input.push(value);
    }

    void pop() {
        if (is_empty())
            throw std::out_of_range("Queue is empty");
        transfer();
        output.pop();
    }

    T& front() {
        if (is_empty())
            throw std::out_of_range("Queue is empty");
        transfer();
        return output.top();
    }

    void clear() {
        input.clear();
        output.clear();
    }

    std::size_t size() const noexcept { return input.size() + output.size(); }
    std::size_t get_capacity() const noexcept { return capacity; }
    bool is_empty() const noexcept { return input.is_empty() && output.is_empty(); }
    bool is_full() const noexcept { return size() == capacity; }
};

template <typename T>
using QueueOnTwoStacks = TwoStackQueue<T>;

template <typename T>
using QueueOnStacks = TwoStackQueue<T>;

enum class types { number, operation, open_bracket, close_bracket };

class Term {
protected:
    types type;

public:
    explicit Term(types term_type) : type(term_type) {}
    virtual ~Term() = default;
    types get_type() const noexcept { return type; }
};

class Number : public Term {
    double value;

public:
    explicit Number(double number) : Term(types::number), value(number) {}
    double get_value() const noexcept { return value; }
};

class Operation : public Term {
    char op;
    std::size_t priority;

public:
    explicit Operation(char operation) : Term(types::operation), op(operation), priority(0) {
        if (op == '+' || op == '-')
            priority = 1;
        else if (op == '*' || op == '/')
            priority = 2;
        else
            throw std::invalid_argument("Unknown operation");
    }

    double apply(double left, double right) const {
        if (op == '/' && std::fabs(right) < COMPARE_NUM)
            throw std::domain_error("Division by zero");

        double result = 0.0;
        switch (op) {
            case '+': result = left + right; break;
            case '-': result = left - right; break;
            case '*': result = left * right; break;
            case '/': result = left / right; break;
            default: throw std::invalid_argument("Unknown operation");
        }

        if (!std::isfinite(result))
            throw std::overflow_error("Non-finite arithmetic result");
        return result;
    }

    char get_operation() const noexcept { return op; }
    std::size_t get_priority() const noexcept { return priority; }
};

class OpenBracket : public Term {
    char bracket;

public:
    OpenBracket() : Term(types::open_bracket), bracket('(') {}
    explicit OpenBracket(char value) : Term(types::open_bracket), bracket(value) {}
    char get_bracket() const noexcept { return bracket; }
};

class CloseBracket : public Term {
    char bracket;

public:
    CloseBracket() : Term(types::close_bracket), bracket(')') {}
    explicit CloseBracket(char value) : Term(types::close_bracket), bracket(value) {}
    char get_bracket() const noexcept { return bracket; }
};

class Translator {
protected:
    std::string expression;
    Vector<Term*> terms;
    Vector<Term*> polish_notation;

    static void clear_pointers(Vector<Term*>& values) {
        values.clear();
    }

    void clear_terms() {
        clear_pointers(polish_notation);
        for (std::size_t i = 0; i < terms.size(); ++i)
            delete terms[i];
        clear_pointers(terms);
    }

    static bool is_digit(char value) noexcept {
        return value >= '0' && value <= '9';
    }

    static double parse_number(std::string text) {
        if (text.empty() || !is_digit(text.front()) || !is_digit(text.back()))
            throw std::invalid_argument("Invalid decimal number");

        for (char& symbol : text)
            if (symbol == ',')
                symbol = '.';

        std::size_t parsed_characters = 0;
        double value = 0.0;
        try {
            value = std::stod(text, &parsed_characters);
        } catch (const std::exception&) {
            throw std::invalid_argument("Number cannot be represented as double");
        }

        if (parsed_characters != text.size() || !std::isfinite(value))
            throw std::invalid_argument("Invalid decimal number");
        return value;
    }

    void add_term(Term* term) {
        try {
            terms.push_back(term);
        } catch (...) {
            delete term;
            throw;
        }
    }

public:
    explicit Translator(std::string expr) : expression(std::move(expr)) {}

    Translator(const Translator&) = delete;
    Translator& operator=(const Translator&) = delete;

    virtual ~Translator() {
        clear_terms();
    }

    void expression_to_terms() {
        clear_terms();
        try {
            std::size_t i = 0;
            while (i < expression.size()) {
                const char symbol = expression[i];
                if (std::isspace(static_cast<unsigned char>(symbol))) {
                    ++i;
                    continue;
                }

                if (is_digit(symbol)) {
                    const std::size_t start = i;
                    bool has_separator = false;
                    while (i < expression.size()) {
                        const char current = expression[i];
                        if (is_digit(current)) {
                            ++i;
                        } else if (current == '.' || current == ',') {
                            if (has_separator)
                                throw std::invalid_argument("Repeated decimal separator");
                            has_separator = true;
                            ++i;
                        } else {
                            break;
                        }
                    }
                    add_term(new Number(parse_number(expression.substr(start, i - start))));
                    continue;
                }

                switch (symbol) {
                    case '+':
                    case '-':
                    case '*':
                    case '/':
                        add_term(new Operation(symbol));
                        break;
                    case '(':
                    case '[':
                    case '{':
                        add_term(new OpenBracket(symbol));
                        break;
                    case ')':
                    case ']':
                    case '}':
                        add_term(new CloseBracket(symbol));
                        break;
                    default:
                        throw std::invalid_argument(
                            "Unknown character at position " + std::to_string(i + 1));
                }
                ++i;
            }
        } catch (...) {
            clear_terms();
            throw;
        }
    }

    int is_bracket_correct() const {
        Stack<char> brackets;
        for (char symbol : expression) {
            switch (symbol) {
                case '(':
                case '[':
                case '{':
                    brackets.push(symbol);
                    break;
                case ')':
                    if (brackets.is_empty() || brackets.top() != '(')
                        return 1;
                    brackets.pop();
                    break;
                case ']':
                    if (brackets.is_empty() || brackets.top() != '[')
                        return 1;
                    brackets.pop();
                    break;
                case '}':
                    if (brackets.is_empty() || brackets.top() != '{')
                        return 1;
                    brackets.pop();
                    break;
                default:
                    break;
            }
        }
        return brackets.is_empty() ? 0 : 1;
    }

    void syntax_check() const {
        if (terms.is_empty())
            throw std::invalid_argument("Empty expression");
        if (is_bracket_correct() != 0)
            throw std::invalid_argument("Invalid bracket sequence");

        bool operand_expected = true;
        for (std::size_t i = 0; i < terms.size(); ++i) {
            switch (terms[i]->get_type()) {
                case types::number:
                    if (!operand_expected)
                        throw std::invalid_argument("Missing operation before number");
                    operand_expected = false;
                    break;
                case types::operation:
                    if (operand_expected)
                        throw std::invalid_argument("Missing operand before operation");
                    operand_expected = true;
                    break;
                case types::open_bracket:
                    if (!operand_expected)
                        throw std::invalid_argument("Missing operation before bracket");
                    operand_expected = true;
                    break;
                case types::close_bracket:
                    if (operand_expected)
                        throw std::invalid_argument("Empty brackets or missing operand");
                    operand_expected = false;
                    break;
            }
        }

        if (operand_expected)
            throw std::invalid_argument("Expression ends before an operand");
    }

    void to_polish_notation() {
        syntax_check();
        clear_pointers(polish_notation);

        Stack<Term*> operations;
        Queue<Term*> output(terms.size() + 1);
        try {
            for (std::size_t i = 0; i < terms.size(); ++i) {
                Term* current = terms[i];
                if (current->get_type() == types::number) {
                    output.push(current);
                } else if (current->get_type() == types::open_bracket) {
                    operations.push(current);
                } else if (current->get_type() == types::close_bracket) {
                    while (!operations.is_empty() &&
                           operations.top()->get_type() != types::open_bracket) {
                        output.push(operations.top());
                        operations.pop();
                    }
                    if (operations.is_empty())
                        throw std::invalid_argument("Unmatched closing bracket");
                    operations.pop();
                } else {
                    const Operation* current_operation =
                        static_cast<const Operation*>(current);
                    while (!operations.is_empty() &&
                           operations.top()->get_type() == types::operation) {
                        const Operation* previous =
                            static_cast<const Operation*>(operations.top());
                        if (previous->get_priority() < current_operation->get_priority())
                            break;
                        output.push(operations.top());
                        operations.pop();
                    }
                    operations.push(current);
                }
            }

            while (!operations.is_empty()) {
                if (operations.top()->get_type() == types::open_bracket)
                    throw std::invalid_argument("Unmatched opening bracket");
                output.push(operations.top());
                operations.pop();
            }

            while (!output.is_empty()) {
                polish_notation.push_back(output.front());
                output.pop();
            }
        } catch (...) {
            clear_pointers(polish_notation);
            throw;
        }
    }

    double calculate() {
        expression_to_terms();
        to_polish_notation();

        Stack<double> values;
        for (std::size_t i = 0; i < polish_notation.size(); ++i) {
            Term* current = polish_notation[i];
            if (current->get_type() == types::number) {
                values.push(static_cast<const Number*>(current)->get_value());
                continue;
            }
            if (current->get_type() != types::operation)
                throw std::invalid_argument("Unexpected term in polish notation");
            if (values.size() < 2)
                throw std::invalid_argument("Not enough operands");

            const double right = values.top();
            values.pop();
            const double left = values.top();
            values.pop();
            const Operation* operation = static_cast<const Operation*>(current);
            values.push(operation->apply(left, right));
        }

        if (values.size() != 1)
            throw std::invalid_argument("Invalid polish notation");
        return values.top();
    }
};

#endif
