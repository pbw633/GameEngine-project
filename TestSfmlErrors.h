#pragma once

#include <SFML/System/Err.hpp>
#include <sstream>
#include <stdexcept>
#include <string>

namespace TestExceptions {
template <typename Exception, typename Action>
bool throwsException(Action action) {
	try { action(); } catch (const Exception&) { return true; }
	return false;
}
}

namespace TestSfmlErrors {
class Capture {
public:
	Capture() : previous(sf::err().rdbuf(output.rdbuf())) {}
	~Capture() {
		sf::err().rdbuf(previous);
		if (!consumed) sf::err() << output.str();
	}
	Capture(const Capture&) = delete;
	Capture& operator=(const Capture&) = delete;

	std::string text() const { return output.str(); }
	void consume() { consumed = true; }

private:
	std::ostringstream output;
	std::streambuf* previous;
	bool consumed = false;
};

template <typename Action>
void expectLoadFailure(const std::string& expectedPrefix, Action action) {
	Capture capture;
	bool threw = false;
	try { action(); } catch (const std::runtime_error&) { threw = true; }
	const std::string diagnostic = capture.text();
	const size_t newline = diagnostic.find('\n');
	if (!threw || diagnostic.compare(0, expectedPrefix.size(), expectedPrefix) != 0 ||
		newline == std::string::npos || newline != diagnostic.size() - 1) {
		throw std::runtime_error("Expected a failed asset load and its SFML diagnostic");
	}
	capture.consume();
}
}
