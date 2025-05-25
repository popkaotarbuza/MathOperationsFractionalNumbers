#include "Expression.h"
#include "Error.h"

Expression::Expression(const string& inputStr)
    : errorType(NoError), typeOper(Unknown) {

    istringstream iss(inputStr);
    vector<string> tokens;
    string token;

    // Разбиваем входную строку на токены (операнды и оператор)
    while (iss >> token) tokens.push_back(token);

    // Сохраняем оператор
    valOper = tokens.back();
    auto it = operation_dict.find(valOper);
    if (it == operation_dict.end()) {
        errorType = UnsupportedOperator;   // Оператор не поддерживается
        errorAttribute = valOper;
        return;
    }
    typeOper = it->second;

    // Сохраняем операнды
    firstOperand = tokens[0];
    secondOperand = tokens[1];

    // Проверяем знак первого операнда
    if (firstOperand[0] == '-') {
        isFirstOpNegative = true;
        firstOperand = firstOperand.substr(1, firstOperand.length());
    }
    // Проверяем знак второго операнда
    if (secondOperand[0] == '-') {
        isSecondOpNegative = true;
        secondOperand = secondOperand.substr(1, secondOperand.length());
    }

    // Проверка валидности первого операнда
    if (!isFloatNumberValid(firstOperand)) {
        errorType = OperandOutOfRange;
        errorAttribute = firstOperand;
        return;
    }
    // Проверка второго операнда (кроме возведения в степень)
    if (typeOper != Exponentiation && !isFloatNumberValid(secondOperand)) {
        errorType = OperandOutOfRange;
        errorAttribute = secondOperand;
        return;
    }

    // Для сложения, вычитания или умножения ожидается 3 токена (2 операнда и оператор)
    if (typeOper == Addition || typeOper == Subtraction || typeOper == Multiplication) {
        if (tokens.size() != 3) {
            errorType = OnlyTwoOperands;
            errorAttribute = inputStr;
            return;
        }
    }
    // Для деления ожидается 4 токена (2 операнда, точность и оператор)
    else if (typeOper == Division) {
        if (tokens.size() != 4) {
            errorType = OnlyThreeOperands;
            errorAttribute = inputStr;
            return;
        }
        // Проверка деления на ноль
        string temp = secondOperand;
        temp.erase(remove(temp.begin(), temp.end(), '0'), temp.end());
        temp.erase(remove(temp.begin(), temp.end(), '.'), temp.end());

        if (temp.empty()) {
            errorType = DivisionByZero;
            errorAttribute = inputStr;
            return;
        }

        // Проверка корректности точности (3-го аргумента)
        for (const char& t : tokens[2]) {
            if (!isdigit(t)) {
                errorType = InvalidPrecisionRange;
                errorAttribute = tokens[2];
                return;
            }
        }
        int p = stoi(tokens[2]);
        if (p < 0 || p > 100) {
            errorType = InvalidPrecisionRange;
            errorAttribute = tokens[2];
            return;
        }
        precision = p;
    }
    // Для возведения в степень
    else if (typeOper == Exponentiation) {
        for (const char& ch : secondOperand) {
            if (!isdigit(ch)) {
                errorType = InvalidExponentRange;
                if (tokens[1] == valOper) errorAttribute = "";
                else errorAttribute = tokens[1];
                return;
            }
        }
        int exp = stoi(tokens[1]);
        if (exp < -100 || exp > 100) {
            errorType = InvalidExponentRange;
            errorAttribute = tokens[1];
            return;
        }
        // Если степень отрицательная, проверяем точность (4 токена)
        if (isSecondOpNegative) {
            if (tokens.size() != 4) {
                errorType = OnlyThreeOperands;
                errorAttribute = inputStr;
                return;
            }
            // Проверка точности
            for (const char& t : tokens[2]) {
                if (!isdigit(t)) {
                    errorType = InvalidPrecisionRange;
                    errorAttribute = tokens[2];
                    return;
                }
            }
            int p = stoi(tokens[2]);
            if (p < 0 || p > 100) {
                errorType = InvalidPrecisionRange;
                errorAttribute = tokens[2];
                return;
            }
            precision = p;
        }
        // Если степень неотрицательная, только 3 токена
        else {
            if (tokens.size() != 3) {
                errorType = OnlyTwoOperands;
                errorAttribute = inputStr;
                return;
            }
        }
    }
}

// Вычисляет результат выражения и возвращает его в виде строки.
/// Вычисляет результат математического выражения для двух операндов, учитывая знак, операцию и точность.
/// Использует длинную арифметику (LongFloatNumber).
/// Поддерживаются: сложение, вычитание, умножение, деление (с точностью), возведение в степень (в т.ч. отрицательную).
/// Корректно расставляет знак минус в ответе.
/// \return строка с результатом вычисления
string Expression::calculateExpr() {
    LongFloatNumber result;         // Результат вычисления
    string resultStr = "";          // Строка для финального ответа (возможно, с минусом)

    LongFloatNumber firstNum(firstOperand);   // Первый операнд
    LongFloatNumber secondNum(secondOperand); // Второй операнд

    switch (typeOper) {
    case Addition: {
        int cmp = compareOperands(); // Сравниваем модульные значения операндов

        // Оба операнда отрицательные: сумма отрицательных чисел
        if (isFirstOpNegative && isSecondOpNegative) {
            result = firstNum + secondNum;
            resultStr = "-";
        }
        // Оба операнда положительные: обычное сложение
        else if (!isFirstOpNegative && !isSecondOpNegative) {
            result = firstNum + secondNum;
        }
        // Первый отрицательный, второй положительный: вычисляем разность и определяем знак
        else if (isFirstOpNegative && !isSecondOpNegative) {
            if (cmp == 0) { // Числа равны по модулю
                result = LongFloatNumber("0.0");
            }
            else if (cmp == -1) { // |first| < |second|
                result = secondNum - firstNum;
            }
            else { // |first| > |second|
                result = firstNum - secondNum;
                resultStr = "-";
            }
        }
        // Первый положительный, второй отрицательный
        else if (!isFirstOpNegative && isSecondOpNegative) {
            if (cmp == 0) {
                result = LongFloatNumber("0.0");
            }
            else if (cmp == -1) {
                result = firstNum - secondNum;
            }
            else {
                result = secondNum - firstNum;
                resultStr = "-";
            }
        }
        break;
    }

    case Subtraction: {
        int cmp = compareOperands(); // Сравниваем модульные значения

        // Операнды равны — результат ноль
        if (cmp == 0) {
            result = LongFloatNumber("0.0");
        }
        // |first| < |second| — результат отрицательный
        else if (cmp == -1) {
            result = secondNum - firstNum;
            resultStr = "-";
        }
        // |first| > |second| — результат положительный
        else {
            result = firstNum - secondNum;
        }
        break;
    }

    case Multiplication:
        // Обычное умножение
        result = firstNum * secondNum;
        // Если только один операнд отрицателен — результат отрицательный
        if ((isFirstOpNegative && !isSecondOpNegative) || (!isFirstOpNegative && isSecondOpNegative)) {
            resultStr = "-";
        }
        break;

    case Division:
        // Устанавливаем нужную точность перед делением
        firstNum.setPrecision(precision);
        result = firstNum / secondNum;
        // Если только один операнд отрицателен — результат отрицательный
        if ((isFirstOpNegative && !isSecondOpNegative) || (!isFirstOpNegative && isSecondOpNegative)) {
            resultStr = "-";
        }
        break;

    case Exponentiation: {
        int exponentValue = stoi(secondOperand); // Значение степени

        // Обычное возведение в степень
        result = firstNum ^ secondNum;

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
        break;
    }
    }

    resultStr += result.getResult(); // Формируем строку-ответ (возможно, с минусом)
    return resultStr;
}





/// Сравнивает два неотрицательных десятичных числа, записанных в виде строк.
/// Формат строк: только цифры и одна точка, например "123.45".
/// \return +1, если первое больше второго; -1, если первое меньше второго; 0, если равны.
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
    if (intA.empty()) intA = "0";
    if (intB.empty()) intB = "0";

    // --- Сравниваем длину целых частей ---
    // Большее количество цифр в целой части — большее число
    if (intA.length() > intB.length()) return 1;
    if (intA.length() < intB.length()) return -1;

    // --- Если длины равны, сравниваем целые части посимвольно ---
    // Строковое сравнение, так как длины одинаковы
    if (intA > intB) return 1;
    if (intA < intB) return -1;

    // --- Если целые части равны, сравниваем дробные ---
    // Дополняем дробные части нулями справа до одинаковой длины
    int len = max(fracA.length(), fracB.length());
    fracA.resize(len, '0');
    fracB.resize(len, '0');

    // Строковое сравнение дробной части
    if (fracA > fracB) return 1;
    if (fracA < fracB) return -1;

    // --- Если и дробные равны, числа совпадают ---
    return 0;
}

ErrorType Expression::getErrorType() const {
    return this->errorType;
}
string Expression::getErrorAttribute() const {
    return this->errorAttribute;
}

/// Проверяет, что строка — корректное неотрицательное десятичное число с плавающей точкой.
/// Формат: только цифры и одна точка, точка не в начале и не в конце.
/// Например, "12.345" — валидно, ".123", "123.", "12..3", "-12.3", "12a.3" — невалидно.
/// \param operand строка-операнд
/// \return true — если число валидно, false — если нет
bool Expression::isFloatNumberValid(const string& operand) {
    // Считаем количество точек в строке
    int dotCount = count(operand.begin(), operand.end(), '.');
    // Должна быть ровно одна точка и не в начале/конце
    if (dotCount != 1 || operand.back() == '.' || operand[0] == '.') {
        return false;
    }

    // Все символы должны быть цифрой или точкой
    for (const char& ch : operand) {
        if (!isdigit(ch) && ch != '.') {
            return false;
        }
    }

    // Если дошли до сюда — строка корректная
    return true;
}


