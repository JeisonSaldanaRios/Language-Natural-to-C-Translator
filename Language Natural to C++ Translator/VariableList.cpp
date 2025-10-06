#include "VariableList.h"

#include <sstream>

VariableList::VariableList()
{
	this->head = nullptr;

}
void VariableList::add(std::string value)
{
	Node* newNode = new Node();
	newNode->setValue(value);
	newNode->setNext(nullptr);
	if (head == nullptr)
	{
		head = newNode;
	}
	else
	{
		Node* assistant = head;
		while (assistant->getNext() != nullptr)
		{
			assistant = assistant->getNext();
		}
		assistant->setNext(newNode);
	}
}
void VariableList::add(std::string value, bool isStructure)
{
	Node* newNode = new Node();
	newNode->setValue(value);
	newNode->setIsStructure(isStructure);
	newNode->setNext(nullptr);
	if (head == nullptr)
	{
		head = newNode;
	}
	else
	{
		Node* assistant = head;
		while (assistant->getNext() != nullptr)
		{
			assistant = assistant->getNext();
		}
		assistant->setNext(newNode);
	}
}
bool VariableList::searchValue(std::string value)
{
	if (!head) return false;
	Node* newNode = head;
	while (newNode)
	{
		if (newNode->getValue() == value) return true;
		newNode = newNode->getNext();
	}
	return false;
}
void VariableList::resumeCode()
{
	if (!head) return;
	Node* newNode = head;
	while (newNode)
	{
		if (!newNode->getValue().empty() && newNode->getValue()[0] == '\t')
		{
			searchShortCode(newNode);
		}
		newNode = newNode->getNext();
	}
}
void VariableList::searchShortCode(Node* node)
{
	while (node->getNext() && !node->getNext()->getValue().empty() && node->getNext()->getValue()[0] == '\t')
	{
		node->setValue(node->getValue() + node->getNext()->getValue());
		node->setNext(node->getNext()->getNext());
	}
}
void VariableList::resumeStructure()
{
	resumeCode();
	Node* newNode = head;
	while (newNode)
	{
		if (newNode->getIsStructure())
		{
			if (newNode->getNext()) {

				while (newNode->getNext() && newNode->getNext()->getValue() == "") {
					Node* emptyNode = newNode->getNext();
					newNode->setNext(emptyNode->getNext());
					delete emptyNode;
				}
				newNode->setValue(insertInStructure(newNode->getValue(), newNode->getNext()->getValue()));
				newNode->setNext(newNode->getNext()->getNext());
			}
		}
		
		newNode = newNode->getNext();
	}
}
std::string VariableList::insertInStructure(std::string structure, std::string code) {
	size_t pos = structure.find_last_of('}');
	if (pos == std::string::npos) return structure;

	std::string result = structure.substr(0, pos);
	result += code;
	result += "\n";
	result += structure.substr(pos);

	return result;
}


std::string VariableList::getCodeText()
{
	resumeStructure();

	std::string codeGenerated;
	if (!head) return "";
	Node* newNode = head;
	while (newNode)
	{
		codeGenerated += newNode->getValue();
		newNode = newNode->getNext();
	}
	codeGenerated = putInsideMain();
	return codeGenerated;
}
std::string VariableList::putInsideMain() {
	Node* mainNode = getMainFunctionNode();
	if (!mainNode) return "Funcion principal no generada";

	std::string mainFunctionCode = mainNode->getValue();
	std::string functionsCode = "";
	Node* newNode = head;
	int indentLevel = 1;

	while (newNode) {
		if (!isFunction(newNode) && newNode != mainNode) {
			std::istringstream ss(newNode->getValue());
			std::string line;
			makeIndentation(mainFunctionCode, ss, line, indentLevel);
		}
		else if (newNode->getValue() != mainFunctionCode)
		{
			functionsCode += newNode->getValue();
		}
		newNode = newNode->getNext();
	}
	mainFunctionCode = functionsCode + "\n" + mainFunctionCode;
	return mainFunctionCode;
}

void VariableList::makeIndentation(std::string& mainFunctionCode, std::istringstream& ss, std::string& line, int& indentLevel) {
	while (std::getline(ss, line)) {
		size_t firstChar = line.find_first_not_of(" \t");
		if (firstChar != std::string::npos)
			line = line.substr(firstChar);

		int currentIndent = indentLevel;
		if (!line.empty() && line[0] == '}')
			currentIndent = std::max(1, indentLevel - 1);

		std::string indent = "";
		for (int i = 0; i < currentIndent; ++i) indent += "\t";

		mainFunctionCode = insertInStructure(mainFunctionCode, indent + line);

		for (char c : line) {
			if (c == '{') indentLevel++;
			else if (c == '}') indentLevel = std::max(1, indentLevel - 1);
		}
	}
}

bool VariableList::isFunction(Node* node)
{
	std::string value = node->getValue();
	bool hasParentheses = false;
	bool hasBraces = false;

	for (int i = 0; i < value.length(); ++i) {
		if (value[i] == '(') hasParentheses = true;
		if (value[i] == '{') hasBraces = true;
	}

	std::string firstWord = "";
	int i = 0;
	while (i < value.length() && value[i] == ' ') ++i;
	while (i < value.length() && value[i] != ' ') {
		firstWord += value[i];
		++i;
	}

	if ((firstWord == "void" || firstWord == "int" || firstWord == "float" ||
		firstWord == "string" || firstWord == "bool") &&
		hasParentheses && hasBraces)
	{
		return true;
	}
	else {
		return false;
	}
}
Node* VariableList::getMainFunctionNode() {
	Node* current = head;
	while (current) {
		std::string value = current->getValue();

		size_t start = value.find_first_not_of(" \t");
		if (start != std::string::npos)
			value = value.substr(start);

		if (value.rfind("int main(", 0) == 0) {
			return current;
		}

		current = current->getNext();
	}
	return nullptr;
}

//BORRAR
std::string VariableList::getCode()
{
	std::string codeGenerated;
	if (!head) return "";
	Node* newNode = head;
	while (newNode)
	{
		codeGenerated += newNode->getValue();
		newNode = newNode->getNext();
	}
	return codeGenerated;
}