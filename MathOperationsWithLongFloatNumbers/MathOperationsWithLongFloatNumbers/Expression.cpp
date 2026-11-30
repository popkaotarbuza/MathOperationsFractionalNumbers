/**
 * \file Expression.cpp
 * \brief Реализация класса Expression для работы с выражениями и длинной арифметикой.
 */

#include "Expression.h"
#include "Error.h"
#include <algorithm>

Expression::Expression(const string& inputStr)
    : errorType(NoError), typeOper(Unknown), errorAttribute("") {

    // Вектор для хранения токенов, полученных после парсинга строки
    vector<string> tokens;

    // Парсим входную строку на токены (операнды и оператор), если ошибка — сразу выход
    if (!parseInputStrToTokens(tokens, inputStr)) {
        return;
    }

    // Проверяем корректность первого операнда (должен быть числом в допустимом диапазоне)
    if (!isFloatNumberValid(firstOperand)) {
        errorType = OperandOutOfRange;
        errorAttribute = firstOperand;
        return;
    }

    // Проверяем второй операнд на корректность (кроме случая возведения в степень)
    if (typeOper != Exponentiation && !isFloatNumberValid(secondOperand)) {
        errorType = OperandOutOfRange;
        errorAttribute = secondOperand;
        return;
    }
    // Для сложения, вычитания или умножения ожидается ровно 3 токена (2 операнда и оператор)
    if (typeOper == Addition || typeOper == Subtraction || typeOper == Multiplication) {
        if (tokens.size() != 3) {
            errorType = OnlyTwoOperands;
            errorAttribute = inputStr;
            return;
        }
    }
    // Для деления ожидается 4 токена (2 операнда, точность и оператор), валидируем их
    else if (typeOper == Division && !validateDivision(tokens)) {
        return;
    }
    // Для возведения в степень проверяем состав токенов отдельно
    else if (typeOper == Exponentiation && (!validateExponentBase(tokens) || !validateExponentPrecision(tokens))) {
        return;
    }
}

/// Вычисляет результат математического выражения для двух операндов.
/// Использует длинную арифметику (LongFloatNumber).
string Expression::calculateExpr() {
    string resultStr = "";          // Строка для финального ответа (возможно, с минусом)

    // Преобразуем строковые операнды в объекты LongFloatNumber
    LongFloatNumber firstNum(firstOperand);    // Первый операнд
    LongFloatNumber secondNum(secondOperand);  // Второй операнд

    // Сравниваем модули операндов (для определения порядка и знака результата)
    int cmp = compareOperands();

    // В зависимости от типа операции вызываем соответствующую функцию
    switch (typeOper) {
    case Addition: {
        // Выполняем сложение двух чисел
        resultStr = performAddition(firstNum, secondNum, resultStr, cmp);
        break;
    }
    case Subtraction: {
        // Выполняем вычитание второго числа из первого
        resultStr = performSubtraction(firstNum, secondNum, resultStr, cmp);
        break;
    }
    case Multiplication:
        // Выполняем умножение двух чисел
        resultStr = performMultiplication(firstNum, secondNum, resultStr);
        break;

    case Division:
        // Выполняем деление первого числа на второе с заданной точностью
        resultStr = performDivision(firstNum, secondNum, resultStr);
        break;

    case Exponentiation: {
        // Выполняем возведение первого числа в степень второго
        resultStr = performExponentiation(firstNum, secondNum, resultStr);
        break;
    }
    }

    // Возвращаем строку с результатом операции
    return resultStr;
}

/// Сравнивает два неотрицательных десятичных числа в строковом виде.
/// /return +1, если первое больше, -1 если меньше, 0 если равны
int Expression::compareOperands() {
    string a = firstOperand;
    string b = secondOperand;

    // --- Разделяем на целую и дробную части ---

    string intA, fracA;
    int dotA = a.find('.');
    // Если точки нет, вся строка — целая часть
    if (dotA == string::npos) {
        intA = a;
        fracA = "";
    }
    // Иначе делим строку на целую и дробную части
    else {
        intA = a.substr(0, dotA);
        fracA = a.substr(dotA + 1);
    }

    string intB, fracB;
    int dotB = b.find('.');
    if (dotB == string::npos) {
        intB = b;
        fracB = "";
    }
    else {
        intB = b.substr(0, dotB);
        fracB = b.substr(dotB + 1);
    }

    // --- Удаляем ведущие нули из целых частей ---

    intA.erase(0, intA.find_first_not_of('0'));
    intB.erase(0, intB.find_first_not_of('0'));
    // Если осталась пустая строка, это "0"
    if (intA.empty()) {
        intA = "0";
    }
    if (intB.empty()) {
        intB = "0";
    }

    // --- Сравниваем длину целых частей ---
    // Большее количество цифр в целой части — большее число
    if (intA.length() > intB.length()) {
        return 1;
    }
    if (intA.length() < intB.length()) {
        return -1;
    }

    // --- Если длины равны, сравниваем целые части посимвольно ---
    // Строковое сравнение, так как длины одинаковы
    if (intA > intB) {
        return 1;
    }
    if (intA < intB) {
        return -1;
    }

    // --- Если целые части равны, сравниваем дробные ---
    // Дополняем дробные части нулями справа до одинаковой длины
    int len = max(fracA.length(), fracB.length());
    fracA.resize(len, '0');
    fracB.resize(len, '0');

    // Строковое сравнение дробной части
    if (fracA > fracB) {
        return 1;
    }
    if (fracA < fracB) {
        return -1;
    }

    // --- Если и дробные равны, числа совпадают ---
    return 0;
}

ErrorType Expression::getErrorType() const {
    return this->errorType;
}
string Expression::getErrorAttribute() const {
    return this->errorAttribute;
}

/// Проверяет, что строка — корректное неотрицательное десятичное число с точкой.
/// /param operand строка-операнд
/// /return true — если число валидно, false — если нет
bool Expression::isFloatNumberValid(const string& operand) {
    // Считаем количество точек в строке
    int dotCount = count(operand.begin(), operand.end(), '.');
    // Должна быть ровно одна точка и не в начале/конце
    if (dotCount != 1 || operand.back() == '.' || operand[0] == '.') {
        return false;
    }

    // Все символы должны быть цифрой или точкой
    if (!std::all_of(operand.begin(), operand.end(),
                 [](char ch) { return std::isdigit(static_cast<unsigned char>(ch)) || ch == '.'; })) {
        return false;
    }

    // Если дошли до сюда — строка корректная
    return true;
}

bool Expression::validateDivision(const vector<string>& tokens) {
    if (tokens.size() != 4) {
        errorType = OnlyThreeOperands;
        return false;
    }
    // Проверка деления на ноль
    string temp = secondOperand;
    temp.erase(remove(temp.begin(), temp.end(), '0'), temp.end());
    temp.erase(remove(temp.begin(), temp.end(), '.'), temp.end());

    if (temp.empty()) {
        errorType = DivisionByZero;
        return false;
    }

    // Проверка корректности точности (3-го аргумента)
    if (!std::all_of(tokens[2].begin(), tokens[2].end(), ::isdigit)) {
        errorType = InvalidPrecisionRange;
        errorAttribute = tokens[2];
        return false;
    }
    int p = stoi(tokens[2]);
    if (p < 0 || p > 100) {
        errorType = InvalidPrecisionRange;
        errorAttribute = tokens[2];
        return false;
    }
    precision = p;
    return true;
}

/// Проверяет случаи неопределённости (0^0), деления на ноль (0 в отрицательной степени),
/// а также корректность диапазона и типа степени(число от - 100 до 100).
bool Expression::validateExponentBase(const vector<string>& tokens) {
    // Проверяем является ли первый операнд нулем
    string temp_firstOp = firstOperand;
    temp_firstOp.erase(remove(temp_firstOp.begin(), temp_firstOp.end(), '0'), temp_firstOp.end());
    temp_firstOp.erase(remove(temp_firstOp.begin(), temp_firstOp.end(), '.'), temp_firstOp.end());
    // Проверяем является ли второй операнд нулем
    string temp_secOp = secondOperand;
    temp_secOp.erase(remove(temp_secOp.begin(), temp_secOp.end(), '0'), temp_secOp.end());
    temp_secOp.erase(remove(temp_secOp.begin(), temp_secOp.end(), '.'), temp_secOp.end());

    // 0^0 — неопределенность
    if (temp_firstOp.empty() && temp_secOp.empty()) {
        errorType = ZeroExponentationByZero;
        return false;
    }
    // 0 ^ отрицательная степень — деление на ноль
    if (temp_firstOp.empty() && isSecondOpNegative) {
        errorType = DivisionByZero;
        return false;
    }

    // Проверяем корректность степени
    if (!std::all_of(secondOperand.begin(), secondOperand.end(), ::isdigit)) {
        errorType = InvalidExponentRange;
        if (tokens[1] == valOper) errorAttribute = "";
        else errorAttribute = tokens[1];
        return false;
    }
    int exp = stoi(tokens[1]);
    if (exp < -100 || exp > 100) {
        errorType = InvalidExponentRange;
        errorAttribute = tokens[1];
        return false;
    }
    return true;
}

/// Проверяет, что для отрицательной степени передано 4 токена, а точность — целое число в диапазоне[0, 100].
/// Для неотрицательной степени — проверяет, что передано 3 токена.
bool Expression::validateExponentPrecision(const vector<string>& tokens) {
    if (isSecondOpNegative) {
        if (tokens.size() != 4) {
            errorType = OnlyThreeOperands;
            return false;
        }
        // Проверка точности
        for (const char& t : tokens[2]) {
            if (!isdigit(t)) {
                errorType = InvalidPrecisionRange;
                errorAttribute = tokens[2];
                return false;
            }
        }
        int p = stoi(tokens[2]);
        if (p < 0 || p > 100) {
            errorType = InvalidPrecisionRange;
            errorAttribute = tokens[2];
            return false;
        }
        precision = p;
    }
    // Если степень неотрицательная, только 3 токена
    else {
        if (tokens.size() != 3) {
            errorType = OnlyTwoOperands;
            return false;
        }
    }
    return true;
}

bool Expression::parseInputStrToTokens(vector<string>& tokens, const string& inputStr) {
    istringstream iss(inputStr);

    string token;

    // Разбиваем входную строку на токены (операнды и оператор)
    while (iss >> token) tokens.push_back(token);

    if (tokens.empty()) {
        errorType = OnlyTwoOperands;
        errorAttribute = inputStr;
        return false;
    }

    // Сохраняем оператор
    valOper = tokens.back();

    auto it = operation_dict.find(valOper);
    if (it == operation_dict.end()) {
        errorType = UnsupportedOperator;   // Оператор не поддерживается
        errorAttribute = valOper;
        return false;
    }
    typeOper = it->second;

    // Сохраняем значения первого и второго операнда
    firstOperand = tokens[0];
    secondOperand = tokens[1];

    // Проверяем, начинается ли первый операнд с минуса — если да, запоминаем знак отдельно и убираем минус из строки
    if (firstOperand[0] == '-') {
        isFirstOpNegative = true;
        firstOperand = firstOperand.substr(1, firstOperand.length());
    }
    // Аналогично для второго операнда: проверяем знак и убираем его из строки
    if (secondOperand[0] == '-') {
        isSecondOpNegative = true;
        secondOperand = secondOperand.substr(1, secondOperand.length());
    }

    return true;
}

string Expression::performAddition(const LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr, int cmp) {
    // Оба операнда отрицательные: сумма отрицательных чисел
    if (isFirstOpNegative && isSecondOpNegative) {
        result = firstOp + secondOp;
        resultStr = "-";
    }
    // Оба операнда положительные: обычное сложение
    else if (!isFirstOpNegative && !isSecondOpNegative) {
        result = firstOp + secondOp;
    }
    // Первый отрицательный, второй положительный: вычисляем разность и определяем знак
    else if (isFirstOpNegative && !isSecondOpNegative) {
        if (cmp == 0) { // Числа равны по модулю
            result = LongFloatNumber("0.0");
        }
        else if (cmp == -1) { // |first| < |second|
            result = secondOp - firstOp;
        }
        else { // |first| > |second|
            result = firstOp - secondOp;
            resultStr = "-";
        }
    }
    // Первый положительный, второй отрицательный
    else if (!isFirstOpNegative && isSecondOpNegative) {
        if (cmp == 0) {
            result = LongFloatNumber("0.0");
        }
        else if (cmp == -1) {
            result = firstOp - secondOp;
        }
        else {
            result = firstOp - secondOp;
            resultStr = "-";
        }
    }
    return resultStr += result.getResult(); // Формируем и возвращаем строку-ответ (возможно, с минусом)
}

string Expression::performSubtraction(const LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr, int cmp) {
    // Операнды равны — результат ноль
    if (cmp == 0) {
        result = LongFloatNumber("0.0");
    }
    // |first| < |second| — результат отрицательный
    else if (cmp == -1) {
        result = secondOp - firstOp;
        resultStr = "-";
    }
    // |first| > |second| — результат положительный
    else {
        result = firstOp - secondOp;
    }
    return resultStr += result.getResult(); // Формируем и возвращаем строку-ответ (возможно, с минусом)
}

string Expression::performMultiplication(const LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr) {
    // Обычное умножение
    result = firstOp * secondOp;
    // Если только один операнд отрицателен — результат отрицательный
    if ((isFirstOpNegative && !isSecondOpNegative) || (!isFirstOpNegative && isSecondOpNegative)) {
        resultStr = "-";
    }
    return resultStr += result.getResult(); // Формируем и возвращаем строку-ответ (возможно, с минусом)
}

string Expression::performDivision(LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr) {
    // Устанавливаем нужную точность перед делением
    firstOp.setPrecision(precision);
    result = firstOp / secondOp;
    // Если только один операнд отрицателен — результат отрицательный
    if ((isFirstOpNegative && !isSecondOpNegative) || (!isFirstOpNegative && isSecondOpNegative)) {
        resultStr = "-";
    }
    return resultStr += result.getResult(); // Формируем и возвращаем строку-ответ (возможно, с минусом)
}

string Expression::performExponentiation(const LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr) {
    int exponentValue = stoi(secondOperand); // Значение степени

    // Обычное возведение в степень
    result = firstOp ^ secondOp;

    // Если степень отрицательная — берём обратное значение (1 / результат)
    if (isSecondOpNegative) {
        LongFloatNumber firstNum("1.0");
        LongFloatNumber secondNum(result.getResult());

        firstNum.setPrecision(precision);
        result = firstNum / secondNum;
    }

    // Если основание отрицательное и степень нечётная — ответ с минусом
    if (isFirstOpNegative && (exponentValue % 2 != 0)) {
        resultStr = "-";
    }
    return resultStr += result.getResult(); // Формируем и возвращаем строку-ответ (возможно, с минусом)
}