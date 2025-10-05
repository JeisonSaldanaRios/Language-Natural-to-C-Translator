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
	operation[5] = new OperatorList("screen");
	operation[6] = new OperatorList("execution");
	resultsByString = "";

	
}
int LogicMenu::getSizeInputText(wstring instruction)
{
	wstringstream ss(instructions);
	wstring line;
	int count = 0;
	while (getline(ss, line))
	{
		count++;
	}
	return count;
}

void LogicMenu::parseInstructions() {
	std::wstringstream ss(instructions);
	std::wstring wline;


	while (std::getline(ss, wline)) {
		string line(wline.begin(), wline.end());
		istringstream iss(line);
		string type = getType(line);
		int priority = getPriority(type);
		instruction.add(priority, line, type);
	}
	instruction.sortByPriority();
}
int LogicMenu::getPriority(string type) {
	if (type == "declaration" || type == "list" || type == "array" || type == "function_call") return 1;
	if (type == "assignment") return 2;
	if (type == "condition" || type == "loop") return 3;
	if (type == "function_definition") return 4;
	if (type == "output" || type == "input") return 5;
	if (type == "program_start") return 6;
	if (type == "program_end") return 7;
	if (type == "comment") return 8;
	if (type == "arithmetic") return 9;
	return 99;
}
string LogicMenu::getType(string line) {
	if (line.find("crear variable") == 0) return "declaration";
	if (line.find("crear lista") == 0) return "list";
	if (line.find("crear arreglo") == 0) return "array";
	if (line.find("asignar valor") == 0) return "assignment";
	if (line.find("si") == 0 || line.find("sino") == 0) return "condition";
	if (line.find("mientras") == 0 || line.find("para") == 0 || line.find("repetir") == 0) return "loop";
	if (line.find("definir funcion") == 0) return "function_definition";
	if (line.find("llamar funcion") == 0) return "function_call";
	if (line.find("mostrar") == 0 || line.find("imprimir") == 0) return "output";
	if (line.find("leer") == 0 || line.find("ingresar") == 0) return "input";
	if (line.find("comenzar programa") == 0) return "program_start";
	if (line.find("terminar programa") == 0 || line.find("fin") == 0) return "program_end";
	if (line.find("comentario") == 0) return "comment";
	if (line.find("sumar") == 0 || line.find("restar") == 0 || line.find("multiplicar") == 0 || line.find("dividir") == 0) return "arithmetic";

	return "unknown";
}


bool LogicMenu::isValidText() {
	parseInstructions();
	InstructionNode* current = instruction.getHead();
    int index = 0;
    while (current) {
        if (!searchByLine(current, index)) return false;
        current = current->getNext();
        index++;
    }
    return true;
}

bool LogicMenu::searchByLine(InstructionNode* actualLine, int count)
{
	resultsByString = "";
	string line = actualLine->getOriginal();
	stringstream ss(line);
	string word;
	int order = 0;
	bool isNumber = false;
	int flag = 0;
	bool staticFlag = false;
	bool isInOrderWord = false;
	bool isCreateFunction = false;
	bool isCall = false;
	bool isCreateVariable = false;
	bool isAssignment = false;

	if (actualLine->getType() == "function_call") isCall = true;
	if (actualLine->getType() == "declaration") isCreateVariable = true;
	if (actualLine->getType() == "assignment") isAssignment = true;

	while (ss >> word)
	{
		string value = word;
		if (value.empty()) return false;
		if (operation[0]->isNumber(value)) isNumber = true;
		if (operation[0]->isWord(value)) isNumber = false;
		if(order == 0) flag = searchCategory(value);
		if (order == 0 && value == "comentario") flag = 7;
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
		if (isCreateVariable)
		{
			if (order == 2 || order == 3) setValues(value, order);
			order++;
			flag = 4;
			continue;

		}
		if (isAssignment)
		{
			if(order == 2) resultsByString = value + " = ";
			if (order == 3) resultsByString += value + ";\n";
			order++;
			continue;

		}
		if ((isInOrderWord || order == 0) && inOrderWords(value, order))
		{
			isInOrderWord = true;
			order++;
			 continue;
		}
		if (flag == 5)
		{
			if (isShowDataEnd(order, value)) break;
			continue;

		}
		if (flag == 6)
		{

			if (actualLine->getType() == "function_definition") isCreateFunction = true;
			if (setExecutionCommands(order, value, isCreateFunction, isCall)) break;
			order++;

			continue;

		}
		if (flag == 7)
		{
			if (order == 0) resultsByString = "//";
			else resultsByString += " " + value;
			order++;
			continue;
		}
		return false;
	}
	if (flag == 5)
	{
		if (order == 1) return true;
		resultsByString += "\";";
		results += resultsByString + "\n";
		resultsByString = "";
		return true;
	}
	if (isCall)
	{
		resultsByString.pop_back();
		resultsByString.pop_back(); 
		resultsByString += ")\n";
	}
	else if (isCreateFunction)
	{
		resultsByString.pop_back();
		resultsByString += ")\n{\n\n}";
	}
	else if (flag == 7) results = "//" + resultsByString;
	results += resultsByString;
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
	if (order == 2) resultsByString = value;
	if (order == 3)
	{
		variables.add(resultsByString);
		resultsByString = createVariable(value) + " " + resultsByString + ";\n";
	}
}

int LogicMenu::searchCategory(string value)
{
	int notFound = 9;
	for (int i = 0; i <= 6; i++)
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
		resultsByString = "";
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
bool LogicMenu::isShowDataEnd(int &order, string value)
{
	if (order == 0)
	{
		resultsByString = operation[0]->getValues(value);
		if (value == "mostrar" || value == "imprimir")
		{
			order += 2;
		}
		if (value == "leer" || value == "ingresar")
		{
			order++;;
		}
		return false;

	}
	if (order == 1)
	{
		resultsByString += " " + value + ";";
		results += resultsByString + "\n";
		resultsByString = "";
		return true;
	}
	if (order > 1)
	{
		if (order == 2)
		{
			resultsByString += " \"" + value;
			order++;
			return false;
		}
		resultsByString += " " + value;
			order++;
		return false;
	}
	return true;
}
bool LogicMenu::setExecutionCommands(int order, string value, bool isCreateFunction, bool isCall)
{
	OperatorList assistant;
	if (order > 1 && isCreateFunction)
	{
		if (order == 4)
		{
			resultsByString.pop_back();
			resultsByString += "(";
		}
		if (order % 2 == 0) assistantResults += value;
		else
		{
			resultsByString += assistant.getValues(value) + " " + assistantResults + ",";
			assistantResults = "";
		}
		return false;
	}
	if (order > 1 && isCall)
	{
		if (order == 2) resultsByString = value + "(";
		else if (order > 2) resultsByString += value + ", ";
		return false;
	}
	if (!isCreateFunction && !isCall)
	{
		resultsByString = assistant.getValues(value);
		return true;
	}
	return false;

}
void LogicMenu::createFunction(int order, string value)
{
	if (order == 3) resultsByString += value + "(";
	if (order == 4) resultsByString = createVariable(value) + " " + resultsByString;
	if (order >= 5)
	{
		if (order % 2) resultsByString += createVariable(value) + " ";
		else resultsByString += value + ",";
	}
}
string LogicMenu::createVariable(string value)
{
	if (value == "decimal") return "float";
	if (value == "entero") return "int";
	if (value == "texto") return "string";
	if (value == "booleano") return "bool";
	if (value == "vacio") return "void";
	return "";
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
