#include "LogicMenu.h"
LogicMenu::LogicMenu(wstring instructions) : conditions(5)
{
	this->fail = NULL;
	this->instructions = instructions;
	operation[0] = new OperatorList("operation");
	operation[1] = new OperatorList("structure");
	operation[2] = new OperatorList("auxiliar");
	operation[3] = new OperatorList("condition");
	operation[4] = new OperatorList("creation");
	resultsByString = "";
	
}
bool LogicMenu::isValidText()
{
	wstringstream ss(instructions);
	wstring line;
	int count = 0;
	while (getline(ss, line))
	{
		if(!searchByLine(line, count)) return false;
		count++;
	}
	return true;
}
bool LogicMenu::searchByLine(wstring line, int count)
{
	wstringstream ss(line);
	wstring word;
	int order = 0;
	bool isNumber = false;
	int flag = 0;
	bool staticFlag = false;
	bool isInOrderWord = false;

	while (ss >> word)
	{
		string value(word.begin(), word.end());
		if (value.empty()) return false;
		if (operation[0]->isNumber(value)) isNumber = true;
		if (operation[0]->isWord(value)) isNumber = false;
		if(order == 0) flag = searchCategory(value);
		if (flag == 0 && order <= 4 && inOrderOperation(order, value))
		{
			if (order != 2) setOperations(value, order);
			order++;
			flag = 0;
			continue;
		}
		if (flag == 1 && order <= 5 && InOrderStructure(order, value))
		{
			order++;
			flag = 1;
			continue;
		}
		if (flag == 4 && order <= 4 && isCreateVariable(order, value))
		{
			if (order == 2 || order == 3) setValues(value, order);
			order++;
			flag = 4;
			continue;

		}
		if ((isInOrderWord || order == 0) && inOrderWords(value, order))
		{
			isInOrderWord = true;
			order++;
			 continue;
		}
		return false;
	}
	//validar tamaño de cada wea
	return true;
}
void LogicMenu::setOperations(string value, int order)
{
	if (order == 0) resultsByString = operation[0]->getValues(value);
	if (order == 1) resultsByString = value + " " + resultsByString;
	if (order == 3)
	{
		results += resultsByString + " " + value + "\n";
		resultsByString = "";
	}
}
void LogicMenu::setValues(string value, int order)
{
	
	if (order == 2)
	{
		resultsByString = value;
	}
	if (order == 3)
	{
		results += createVariable(value) + " " + resultsByString + ";\n";
		resultsByString = "";
	}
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
bool LogicMenu::InOrderStructure(int &order, string value)
{
	if (order == 0 && (value == "mientras" || value == "repetir" || value == "para"))
	{
		assistantResults += operation[0]->getValues(value);
		return true;
	}
	if (order == 1)
	{
		if (value == "hasta")
		{
			return true;
		}
		else
		{
			resultsByString += value + " ";
			order++;
			return true;
		}
	}
	if (order == 2) 
	{
		resultsByString  += value + " ";
		return true;
	}

	if (order == 3 && operation[3]->existValue(value)) {
		resultsByString += operation[3]->getValues(value) + " ";
		return true;
	}
	if (order == 4 && operation[2]->existValue(value)) return true;
	if (order == 5 && (operation[0]->isNumber(value) || operation[0]->isWord(value))) {
		resultsByString += value;
		conditions.push(resultsByString);
		setCondition();
		return true;
	}
	return false;
}
bool LogicMenu::inOrderOperation(int order, string value)
{
	if (order == 0 && (value == "sumar" || value == "restar" || value == "multiplicar" || value == "dividir")) return true;
	if (order == 1 || order == 3) return true;
	if (order == 2 && value == "y") return true;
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
	wstring ws(results.begin(), results.end());
	return ws;
}
bool LogicMenu::inOrderWords(string value, int order)
{
	if (order == 0 && (value == "crear" || value == "valor" || value == "asignar")) return true;
	if (order == 1 && (value == "inicial" || value == "valor"))return true;
	if (order == 2)
	{
		results = results.substr(0, results.size() - 2);
		results += " = " + value + ";\n";
		return true;
	}
	return false;
}
void LogicMenu::setCondition()
{
	for (int i = 0; i < assistantResults.size(); i++)
	{
		if (assistantResults[i] == '(')
		{
			string condition = conditions.pop();
			assistantResults.insert(i + 1, condition);
			break;
		}
	}
	results += assistantResults;
	assistantResults = "";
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