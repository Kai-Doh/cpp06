#include "ScalarConverter.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cmath>
#include <limits>
#include <cctype>

enum Type { CHAR, INT, FLOAT, DOUBLE, PSEUDO_FLOAT, PSEUDO_DOUBLE, UNKNOWN };

static std::string strToLower(const std::string& s) {
	std::string r(s);
	for (size_t i = 0; i < r.size(); ++i)
		r[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(r[i])));
	return r;
}

static Type detectType(const std::string& literal) {
	if (literal.empty())
		return UNKNOWN;

	if (literal.size() == 3 && literal[0] == '\'' && literal[2] == '\'')
		return CHAR;

	const std::string lower = strToLower(literal);
	if (lower == "nanf" || lower == "-inff" || lower == "+inff")
		return PSEUDO_FLOAT;
	if (lower == "nan" || lower == "-inf" || lower == "+inf")
		return PSEUDO_DOUBLE;

	const bool hasDecimal = literal.find('.') != std::string::npos;
	const char last = literal[literal.size() - 1];
	if (hasDecimal && (last == 'f' || last == 'F'))
		return FLOAT;
	if (hasDecimal)
		return DOUBLE;

	size_t i = (literal[0] == '-') ? 1 : 0;
	if (i == literal.size())
		return UNKNOWN;
	for (; i < literal.size(); ++i)
		if (!std::isdigit(static_cast<unsigned char>(literal[i])))
			return UNKNOWN;
	return INT;
}

static void printChar(double d) {
	std::cout << "char: ";
	const bool isNaN = (d != d);
	const bool isInf = (d == std::numeric_limits<double>::infinity() ||
	                    d == -std::numeric_limits<double>::infinity());
	if (isNaN || isInf || d < 0.0 || d > 127.0) {
		std::cout << "impossible" << std::endl;
		return;
	}
	const int i = static_cast<int>(d);
	if (i < 32 || i == 127)
		std::cout << "Non displayable" << std::endl;
	else
		std::cout << "'" << static_cast<char>(i) << "'" << std::endl;
}

static void printInt(double d) {
	std::cout << "int: ";
	const bool isNaN = (d != d);
	const bool isInf = (d == std::numeric_limits<double>::infinity() ||
	                    d == -std::numeric_limits<double>::infinity());
	if (isNaN || isInf ||
	    d > static_cast<double>(std::numeric_limits<int>::max()) ||
	    d < static_cast<double>(std::numeric_limits<int>::min())) {
		std::cout << "impossible" << std::endl;
		return;
	}
	std::cout << static_cast<int>(d) << std::endl;
}

static void printFloat(double d) {
	const float f = static_cast<float>(d);
	std::cout << "float: ";
	if (f != f) {
		std::cout << "nanf" << std::endl;
	} else if (f == std::numeric_limits<float>::infinity()) {
		std::cout << "+inff" << std::endl;
	} else if (f == -std::numeric_limits<float>::infinity()) {
		std::cout << "-inff" << std::endl;
	} else {
		const double fd = static_cast<double>(f);
		double intpart;
		if (std::modf(fd, &intpart) == 0.0 && fd > -9.2e18 && fd < 9.2e18)
			std::cout << static_cast<long long>(f) << ".0f" << std::endl;
		else
			std::cout << std::fixed << std::setprecision(1) << f << "f" << std::endl;
	}
}

static void printDouble(double d) {
	std::cout << "double: ";
	if (d != d) {
		std::cout << "nan" << std::endl;
	} else if (d == std::numeric_limits<double>::infinity()) {
		std::cout << "+inf" << std::endl;
	} else if (d == -std::numeric_limits<double>::infinity()) {
		std::cout << "-inf" << std::endl;
	} else {
		double intpart;
		if (std::modf(d, &intpart) == 0.0 && d > -9.2e18 && d < 9.2e18)
			std::cout << static_cast<long long>(d) << ".0" << std::endl;
		else
			std::cout << std::fixed << std::setprecision(1) << d << std::endl;
	}
}

void ScalarConverter::convert(const std::string& literal) {
	const Type type = detectType(literal);
	double d = 0.0;

	switch (type) {
		case CHAR:
			d = static_cast<double>(literal[1]);
			break;
		case INT:
			d = std::strtod(literal.c_str(), NULL);
			break;
		case FLOAT:
			d = static_cast<double>(static_cast<float>(std::strtod(literal.c_str(), NULL)));
			break;
		case DOUBLE:
			d = std::strtod(literal.c_str(), NULL);
			break;
		case PSEUDO_FLOAT:
		case PSEUDO_DOUBLE: {
			const std::string lower = strToLower(literal);
			if (lower == "nan" || lower == "nanf")
				d = std::numeric_limits<double>::quiet_NaN();
			else if (literal[0] == '+')
				d = std::numeric_limits<double>::infinity();
			else
				d = -std::numeric_limits<double>::infinity();
			break;
		}
		default:
			std::cerr << "Error: invalid literal" << std::endl;
			return;
	}

	printChar(d);
	printInt(d);
	printFloat(d);
	printDouble(d);
}
