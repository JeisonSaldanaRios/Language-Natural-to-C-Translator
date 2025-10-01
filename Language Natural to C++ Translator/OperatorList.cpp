#include "OperatorList.h"
#include <sstream>

OperatorList::OperatorList(std::string data)
{
	this->head = nullptr;
	generateDefaultValues(data);

}

void OperatorList::add(std::string value)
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
bool OperatorList::existValue(std::string value)
{
	if (head->getValue() == value)
	{
		return true;
	}
	Node* assistant = head;
	while (assistant != nullptr)
	{
		if (assistant->getValue() == value) return true;
		assistant = assistant->getNext();
	}
	return false;
}

bool OperatorList::validateInstruction(std::wstring& content)
{
	std::wstringstream ss(content);
	std::wstring word;

	while (ss >> word)
	{
		std::string value(word.begin(), word.end());
		if (value.empty()) return false;
		if (isNumber(value)) continue;
		if (existValue(value) && isWord(value)) continue;
		return false;
	}
	return true;
}
bool OperatorList::isNumber(std::string number)
{
	int count = 0;
	while (number[count] != '\0') {
		if (number[count] < '0' || number[count] > '9') return false;
		count++;
	}
	return true;
}
bool OperatorList::isWord(std::string word)
{
	int count = 0;
	while (word[count] != '\0') {
		if (word[count] >= '0' && word[count] <= '9') return false;
		count++;
	}
	return true;
}
std::string OperatorList::getValues(std::string value)
{
	if (value == "sumar") return "+";
	if (value == "restar") return "-";
	if (value == "multiplicar") return "*";
	if (value == "dividir") return "/";
	if (value == "y")return "&&";
	if (value == "0") return "||";
	if (value == "igual") return "==";
	if (value == "diferente") return "!=";
	if (value == "mayor") return ">";
	if (value == "menor") return "<";
	if (value == "mientras") return "while()\n{\n\n}\n";
	if (value == "para") return "for()\n{\n\n}\n";
	if (value == "repetir") return "{\n\n}\nwhile()\n";
	return "";
}
void OperatorList::generateDefaultValues(std::string data)
{
	if (data == "operation")
	{
		add("sumar");
		add("restar");
		add("multiplicar");
		add("dividir");



		add("resultado");
	}
	else if (data == "structure")
	{
		add("mientras");
		add("repetir");
		add("hasta");
		add("para");
	}
	else if (data == "auxiliar")
	{
		add("a");
		add("de");
		add("que");

	}
	else if (data == "condition")
	{
		add("igual");
		add("diferente");
		add("mayor");
		add("menor");
	}
	else if (data == "creation")
	{
		add("crear");
		add("variable");
		add("entero");
		add("decimal");
		add("texto");
		add("caracter");
		add("booleano");
	}


}