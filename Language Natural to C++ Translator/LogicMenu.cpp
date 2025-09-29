#include "LogicMenu.h"
LogicMenu::LogicMenu(wstring instructions)
{
	this->fail = NULL;
	this->instructions = instructions;
	operation[0] = new OperatorList("operation");
	operation[1] = new OperatorList("structure");
	operation[2] = new OperatorList("auxiliar");
	operation[3] = new OperatorList("condition");
	operation[4] = new OperatorList("creation");
	variables = "";
	
}
bool LogicMenu::isValidText()
{
	std::wstringstream ss(instructions);
	std::wstring line;

	while (std::getline(ss, line))
	{
		if(!searchByLine(line)) return false;
	}
	return true;
}
bool LogicMenu::searchByLine(wstring line)
{
	std::wstringstream ss(line);
	std::wstring word;
	int order = 0;
	bool isNumber = false;
	int flag = 0;
	bool staticFlag = false;

	while (ss >> word)
	{
		std::string value(word.begin(), word.end());
		if (value.empty()) return false;
		if (operation[0]->isNumber(value)) isNumber = true;
		if (operation[0]->isWord(value)) isNumber = false;
		if(order == 0) flag = searchCategory(value);
		if (flag == 0 && order <= 4 && inOrderOperation(order, value, isNumber))
		{
			order++;
			flag = 1;
			continue;
		}
		if (flag == 4 && order <= 4 && isCreateVariable(order, value))
		{
			if (order == 2 || order == 3) variables = createVariable(value) + " " + variables;
			order++;
			flag = 4;
			continue;
		}
		if (inOrderWords(value, order))
		{
			order++;
			 continue;
		}
		return false;
	}
	//validar tamaño de cada wea
	return true;
}
int LogicMenu::searchCategory(string value)
{
	int notFound = 6;
	for (int i = 0; i < 5; i++)
	{
		if (operation[i]->existValue(value))
		{
			return i;
		}
	}
	return notFound;
}
bool LogicMenu::inOrderOperation(int order, string value, bool isNumber)
{
	if (order == 0 && (value == "sumar" || value == "restar" || value == "multiplicar" || value == "dividir")) return true;
	if (order == 1 && isNumber) return true;
	if (order == 2 && value == "y") return true;
	if (order == 3 && isNumber) return true;
	return false;
}
bool LogicMenu::isCreateVariable(int order, string value)
{
	if (order == 0 && value == "crear") return true;
	if (order == 1 && value == "variable") return true;
	if (order == 2) return true;
	if (order == 3 && operation[4]->existValue(value)) return true;
	return false;
}
string LogicMenu::createVariable(string value)
{
	if (value == "decimal") return "float";
	if (value == "entero") return "int";
	if (value == "texto") return "string";
	if (value == "booleano") return "bool";
	return value;
}
wstring LogicMenu::getResultsFile()
{
	wstring ws(variables.begin(), variables.end());
	return ws;
}
bool LogicMenu::inOrderWords(string value, int order)
{
	if (order == 0 && (value == "crear" || value == "valor" || value == "asignar")) return true;
	if (order == 1 && (value == "inicial" || value == "valor"))return true;
	if (order == 2)
	{
		variables = variables + "= " + value + ";";
		return true;
	}
	return false;
}
int LogicMenu::ValueNotFound()
{
	return fail;
}














bool LogicMenu::findByText(string text, string value)
{
	istringstream stream(text);
	string line;
	int numLine = 1;
	while (getline(stream, line)) {
		if (line.find(value) == std::string::npos) {
			return false;
		}
		numLine++;
	}
	return true;
}