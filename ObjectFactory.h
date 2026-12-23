#pragma once
#include <functional>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <utility>
#include <SFML/System/Vector2.hpp>

class BasicMenu;

// Constructs registered object types using a definition path and context supplied by Game.
// Each type supplies its own construction function; returned objects have unique ownership.
class ObjectFactory {
public:
	struct Context {
		sf::Vector2u windowSize{};
		sf::Vector2f menuSize{};
		std::map<std::string, std::function<void()>> actions;
	};

	// ------------------- Adders ----------------------
	template <typename T>
	void registerType(const std::string& type, std::function<std::unique_ptr<T>(const std::string&, const Context&)> constructor);

	// ------------------- Actions ---------------------
	static std::string getDefinitionType(const std::string& definitionPath);
	static std::unique_ptr<BasicMenu> createBasicMenu(const std::string& definitionPath, const Context& context, const std::string& registryPath);

	template <typename T>
	std::unique_ptr<T> createObject(const std::string& type, const std::string& definitionPath, const Context& context) const;

private:
	class DefinitionReader;

	class ConstructorBase {
	public:
		virtual ~ConstructorBase() = default;
		virtual const std::type_info& objectType() const = 0;
	};

	template <typename T>
	class Constructor : public ConstructorBase {
	public:
		explicit Constructor(std::function<std::unique_ptr<T>(const std::string&, const Context&)> function)
			: function(std::move(function)) {}

		const std::type_info& objectType() const override {
			return typeid(T);
		}

		std::function<std::unique_ptr<T>(const std::string&, const Context&)> function;
	};

	std::map<std::string, std::unique_ptr<ConstructorBase>> constructors;

	void addConstructor(const std::string& type, std::unique_ptr<ConstructorBase> constructor);
	const ConstructorBase& findConstructor(const std::string& type, const std::type_info& requestedType) const;
};

template <typename T>
void ObjectFactory::registerType(const std::string& type, std::function<std::unique_ptr<T>(const std::string&, const Context&)> constructor) {
	if (!constructor) {
		throw std::invalid_argument("ObjectFactory: Constructor cannot be empty");
	}
	addConstructor(type, std::make_unique<Constructor<T>>(std::move(constructor)));
}

template <typename T>
std::unique_ptr<T> ObjectFactory::createObject(const std::string& type, const std::string& definitionPath, const Context& context) const {
	const ConstructorBase& constructor = findConstructor(type, typeid(T));
	const Constructor<T>& typedConstructor = static_cast<const Constructor<T>&>(constructor);
	std::unique_ptr<T> object = typedConstructor.function(definitionPath, context);
	if (!object) {
		throw std::runtime_error("ObjectFactory: Constructor returned no object for type " + type);
	}
	return object;
}
