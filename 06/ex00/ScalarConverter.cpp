#include "ScalarConverter.hpp"
#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>

ScalarConverter::ScalarConverter(){}

ScalarConverter::ScalarConverter(const ScalarConverter&){}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter&)
{
    return *this;
}

ScalarConverter::~ScalarConverter(){}

enum LiteralType
{
    CHAR_LITERAL,
    INT_LITERAL,
    FLOAT_LITERAL,
    DOUBLE_LITERAL,
    INVALID_LITERAL
};

static bool isDigit(char character)
{
    return character >= '0' && character <= '9';
}

static bool isPrintable(char character)
{
    return std::isprint(static_cast<unsigned char>(character)) != 0;
}

static LiteralType detectType(const std::string& literal)
{
    if(literal.empty())
        return INVALID_LITERAL;
    if(literal.size() == 1 && !isDigit(literal[0])
        && isPrintable(literal[0]))
        return CHAR_LITERAL;
    if(literal.size() == 3 && literal[0] == '\'' && literal[2] == '\''
        && isPrintable(literal[1]) && literal[1] != '\''
        && literal[1] != '\\')
        return CHAR_LITERAL;
    if(literal == "nanf" || literal == "+inff" || literal == "-inff")
        return FLOAT_LITERAL;
    if(literal == "nan" || literal == "+inf" || literal == "-inf")
        return DOUBLE_LITERAL;

    std::string::size_type position = 0;
    if(literal[position] == '+' || literal[position] == '-')
        ++position;
    bool hasDigits = false;
    while(position < literal.size() && isDigit(literal[position]))
    {
        hasDigits = true;
        ++position;
    }
    bool hasPoint = position < literal.size() && literal[position] == '.';
    if(hasPoint)
    {
        ++position;
        while(position < literal.size() && isDigit(literal[position]))
        {
            hasDigits = true;
            ++position;
        }
    }
    if(!hasDigits)
        return INVALID_LITERAL;
    bool hasExponent = position < literal.size()
        && (literal[position] == 'e' || literal[position] == 'E');
    if(hasExponent)
    {
        ++position;
        if(position < literal.size()
            && (literal[position] == '+' || literal[position] == '-'))
            ++position;
        std::string::size_type exponentStart = position;
        while(position < literal.size() && isDigit(literal[position]))
            ++position;
        if(position == exponentStart)
            return INVALID_LITERAL;
    }
    if(position == literal.size())
        return hasPoint || hasExponent ? DOUBLE_LITERAL : INT_LITERAL;
    if(position + 1 == literal.size() && literal[position] == 'f'
        && (hasPoint || hasExponent))
        return FLOAT_LITERAL;
    return INVALID_LITERAL;
}

static bool parseFloat(const std::string& literal, float& value)
{
    if(literal == "nanf")
        value = std::numeric_limits<float>::quiet_NaN();
    else if(literal == "+inff")
        value = std::numeric_limits<float>::infinity();
    else if(literal == "-inff")
        value = -std::numeric_limits<float>::infinity();
    else
    {
        std::istringstream input(literal.substr(0, literal.size() - 1));
        input.imbue(std::locale::classic());
        input >> value;
        return !input.fail() && input.eof();
    }
    return true;
}

static bool parseDouble(const std::string& literal, double& value)
{
    if(literal == "nan")
        value = std::numeric_limits<double>::quiet_NaN();
    else if(literal == "+inf")
        value = std::numeric_limits<double>::infinity();
    else if(literal == "-inf")
        value = -std::numeric_limits<double>::infinity();
    else
    {
        std::istringstream input(literal);
        input.imbue(std::locale::classic());
        input >> value;
        return !input.fail() && input.eof();
    }
    return true;
}

static bool fitsInteger(double value, double minimum, double maximum)
{
    if(value != value || value > std::numeric_limits<double>::max()
        || value < -std::numeric_limits<double>::max())
        return false;
    double truncated = value < 0 ? std::ceil(value) : std::floor(value);
    return truncated >= minimum && truncated <= maximum;
}

static bool fitsChar(double value)
{
    return fitsInteger(value, std::numeric_limits<char>::min(),
        std::numeric_limits<char>::max());
}

static bool fitsInt(double value)
{
    return fitsInteger(value, std::numeric_limits<int>::min(),
        std::numeric_limits<int>::max());
}

static void printChar(char value)
{
    if(isPrintable(value))
        std::cout << "char: '" << value << "'" << std::endl;
    else
        std::cout << "char: Non displayable" << std::endl;
}

template <typename T>
static std::string formatNumber(T value)
{
    if(value != value)
        return "nan";
    if(value == std::numeric_limits<T>::infinity())
        return "+inf";
    if(value == -std::numeric_limits<T>::infinity())
        return "-inf";

    const int usualPrecision = std::numeric_limits<T>::digits10;
    // Up to three extra digits suffice for a binary float or double to round-trip.
    std::string result;
    for(int precision = usualPrecision; precision <= usualPrecision + 3; ++precision)
    {
        std::ostringstream output;
        output.imbue(std::locale::classic());
        output.precision(precision);
        output << value;
        result = output.str();

        std::istringstream input(result);
        input.imbue(std::locale::classic());
        T parsed;
        if((input >> parsed) && parsed == value)
            break;
    }
    std::string::size_type exponent = result.find_first_of("eE");
    if(result.find('.') == std::string::npos)
    {
        if(exponent == std::string::npos)
            result += ".0";
        else
            result.insert(exponent, ".0");
    }
    return result;
}

static void printFloat(float value)
{
    std::cout << "float: " << formatNumber(value) << "f" << std::endl;
}

static void printDouble(double value)
{
    std::cout << "double: " << formatNumber(value) << std::endl;
}

static void printImpossible()
{
    std::cout << "char: impossible\nint: impossible\n"
        << "float: impossible\ndouble: impossible" << std::endl;
}

static void convertChar(char value)
{
    printChar(value);
    std::cout << "int: " << static_cast<int>(value) << std::endl;
    printFloat(static_cast<float>(value));
    printDouble(static_cast<double>(value));
}

static void convertInt(int value)
{
    if(fitsChar(value))
        printChar(static_cast<char>(value));
    else
        std::cout << "char: impossible" << std::endl;
    std::cout << "int: " << value << std::endl;
    printFloat(static_cast<float>(value));
    printDouble(static_cast<double>(value));
}

static void convertFloat(float value)
{
    if(fitsChar(value))
        printChar(static_cast<char>(value));
    else
        std::cout << "char: impossible" << std::endl;
    if(fitsInt(value))
        std::cout << "int: " << static_cast<int>(value) << std::endl;
    else
        std::cout << "int: impossible" << std::endl;
    printFloat(value);
    printDouble(static_cast<double>(value));
}

static void convertDouble(double value)
{
    if(fitsChar(value))
        printChar(static_cast<char>(value));
    else
        std::cout << "char: impossible" << std::endl;
    if(fitsInt(value))
        std::cout << "int: " << static_cast<int>(value) << std::endl;
    else
        std::cout << "int: impossible" << std::endl;
    if(value == value && value <= std::numeric_limits<double>::max()
        && value >= -std::numeric_limits<double>::max()
        && (value > std::numeric_limits<float>::max()
            || value < -std::numeric_limits<float>::max()))
        std::cout << "float: impossible" << std::endl;
    else
        printFloat(static_cast<float>(value));
    printDouble(value);
}

void ScalarConverter::convert(const std::string& literal)
{
    LiteralType type = detectType(literal);
    if(type == CHAR_LITERAL)
        convertChar(literal.size() == 1 ? literal[0] : literal[1]);
    else if(type == INT_LITERAL)
    {
        int value;
        std::istringstream input(literal);
        input.imbue(std::locale::classic());
        input >> value;
        if(!input.fail() && input.eof())
            convertInt(value);
        else
            printImpossible();
    }
    else if(type == FLOAT_LITERAL)
    {
        float value;
        if(parseFloat(literal, value))
            convertFloat(value);
        else
            printImpossible();
    }
    else if(type == DOUBLE_LITERAL)
    {
        double value;
        if(parseDouble(literal, value))
            convertDouble(value);
        else
            printImpossible();
    }
    else
        printImpossible();
}
