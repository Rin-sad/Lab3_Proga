#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int MAX_WORDS = 50;
const int MAX_WORD_LENGTH = 10;
const int MAX_SEARCH_LENGTH = 200000;

bool isLatinLetter(char symbol) {
    return (symbol >= 'A' && symbol <= 'Z') ||
           (symbol >= 'a' && symbol <= 'z');
}

bool isRussianLetter(char symbol) {
    unsigned char code = (unsigned char)symbol;
    if (code >= 192 && code <= 223) return true;
    if (code >= 224) return true;
    if (code == 168 || code == 184) return true;
    return false;
}

bool isLetter(char symbol) {
    return isLatinLetter(symbol) || isRussianLetter(symbol);
}

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

bool isWordSymbol(char symbol) {
    return isLetter(symbol) || isDigit(symbol);
}

bool isSpaceSymbol(char symbol) {
    return symbol == ' ' || symbol == '\t' ||
           symbol == '\r' || symbol == '\n';
}

bool isPunctuation(char symbol) {
    return !isWordSymbol(symbol) && !isSpaceSymbol(symbol);
}

char lowerChar(char symbol) {
    unsigned char code = (unsigned char)symbol;

    if (code >= 65 && code <= 90) {
        code = (unsigned char)(code + 32);
    } else if (code >= 192 && code <= 223) {
        code = (unsigned char)(code + 32);
    } else if (code == 168) {
        code = 184;
    }

    return (char)code;
}

char upperChar(char symbol) {
    unsigned char code = (unsigned char)symbol;

    if (code >= 97 && code <= 122) {
        code = (unsigned char)(code - 32);
    } else if (code >= 224) {
        code = (unsigned char)(code - 32);
    } else if (code == 184) {
        code = 168;
    }

    return (char)code;
}

bool sameLetter(char first, char second) {
    if (!isLetter(first) || !isLetter(second)) return false;
    return lowerChar(first) == lowerChar(second);
}

vector<string> splitWords(const string& text) {
    vector<string> words;
    string currentWord;
    int i;

    for (i = 0; i < (int)text.length(); i++) {
        if (isWordSymbol(text[i])) {
            currentWord.push_back(text[i]);
        } else if (currentWord.length() > 0) {
            words.push_back(currentWord);
            currentWord = "";
        }
    }

    if (currentWord.length() > 0) {
        words.push_back(currentWord);
    }

    return words;
}

string removeLastSpace(const string& text) {
    int length = (int)text.length();
    string result;
    int i;

    if (length == 0 || text[length - 1] != ' ') return text;

    for (i = 0; i < length - 1; i++) {
        result.push_back(text[i]);
    }

    return result;
}

string removeExtraSpaces(const string& text) {
    string result;
    bool previousWasSpace = false;
    int i;

    for (i = 0; i < (int)text.length(); i++) {
        if (isSpaceSymbol(text[i])) {
            if (result.length() > 0) previousWasSpace = true;
        } else {
            if (previousWasSpace && text[i] != '.') {
                result.push_back(' ');
            }
            result.push_back(text[i]);
            previousWasSpace = false;
        }
    }

    return result;
}

string removeExtraPunctuation(const string& text) {
    string result;
    int i = 0;

    while (i < (int)text.length()) {
        if (!isPunctuation(text[i])) {
            result.push_back(text[i]);
            i++;
        } else {
            int start = i;
            int dotCount = 0;
            bool hasEllipsis = false;

            while (i < (int)text.length() && isPunctuation(text[i])) {
                if (text[i] == '.') {
                    dotCount++;
                    if (dotCount >= 3) hasEllipsis = true;
                } else {
                    dotCount = 0;
                }
                i++;
            }

            result = removeLastSpace(result);

            if (hasEllipsis) {
                result += "...";
            } else {
                char punctuation = text[start];
                if (i == (int)text.length() && text[i - 1] == '.') {
                    punctuation = '.';
                }
                result.push_back(punctuation);
            }
        }
    }

    return result;
}

string fixCase(const string& text) {
    string result = text;
    int i = 0;

    while (i < (int)result.length()) {
        if (isWordSymbol(result[i])) {
            int firstLetter = -1;

            while (i < (int)result.length() && isWordSymbol(result[i])) {
                if (firstLetter == -1 && isLetter(result[i])) {
                    firstLetter = i;
                }
                i++;
            }

            int j;
            int wordStart = firstLetter;
            if (wordStart == -1) wordStart = i;

            for (j = wordStart; j < i; j++) {
                if (isLetter(result[j])) {
                    if (j == firstLetter) result[j] = upperChar(result[j]);
                    else result[j] = lowerChar(result[j]);
                }
            }
        } else {
            i++;
        }
    }

    return result;
}

string editText(const string& text) {
    string result = removeExtraSpaces(text);
    result = removeExtraPunctuation(result);
    result = removeExtraSpaces(result);
    result = fixCase(result);
    return result;
}

void printWords(const vector<string>& words) {
    int i;

    if (words.size() == 0) {
        cout << "Подходящих слов нет\n";
        return;
    }

    for (i = 0; i < (int)words.size(); i++) {
        if (i > 0) cout << ' ';
        cout << words[i];
    }
    cout << '\n';
}

int compareWords(const string& first, const string& second) {
    int firstLength = (int)first.length();
    int secondLength = (int)second.length();
    int minLength = firstLength;
    int i;

    if (secondLength < minLength) minLength = secondLength;

    for (i = 0; i < minLength; i++) {
        unsigned char firstCode = (unsigned char)lowerChar(first[i]);
        unsigned char secondCode = (unsigned char)lowerChar(second[i]);

        if (firstCode < secondCode) return -1;
        if (firstCode > secondCode) return 1;
    }

    if (firstLength < secondLength) return -1;
    if (firstLength > secondLength) return 1;
    return 0;
}

vector<string> reverseWords(const vector<string>& words) {
    vector<string> result;
    int i;

    for (i = (int)words.size() - 1; i >= 0; i--) {
        result.push_back(words[i]);
    }

    return result;
}

vector<string> sortWords(const vector<string>& words) {
    vector<string> result = words;
    int i;
    int j;

    for (i = 0; i < (int)result.size(); i++) {
        for (j = 0; j + 1 < (int)result.size() - i; j++) {
            if (compareWords(result[j + 1], result[j]) < 0) {
                string temporary = result[j];
                result[j] = result[j + 1];
                result[j + 1] = temporary;
            }
        }
    }

    return result;
}

bool wordHasDigit(const string& word) {
    int i;

    for (i = 0; i < (int)word.length(); i++) {
        if (isDigit(word[i])) return true;
    }

    return false;
}

vector<string> wordsWithoutDigits(const vector<string>& words) {
    vector<string> result;
    int i;

    for (i = 0; i < (int)words.size(); i++) {
        if (!wordHasDigit(words[i])) result.push_back(words[i]);
    }

    return result;
}

bool hasRepeatedLetters(const string& word) {
    int i;
    int j;

    for (i = 0; i < (int)word.length(); i++) {
        if (isLetter(word[i])) {
            for (j = 0; j < i; j++) {
                if (sameLetter(word[i], word[j])) return true;
            }
        }
    }

    return false;
}

vector<string> wordsWithRepeatedLetters(const vector<string>& words) {
    vector<string> result;
    int i;

    for (i = 0; i < (int)words.size(); i++) {
        if (hasRepeatedLetters(words[i])) result.push_back(words[i]);
    }

    return result;
}

bool firstLetterAppearsAgain(const string& word) {
    int firstLetter = -1;
    int i;

    for (i = 0; i < (int)word.length(); i++) {
        if (isLetter(word[i])) {
            firstLetter = i;
            break;
        }
    }

    if (firstLetter == -1) return false;

    for (i = firstLetter + 1; i < (int)word.length(); i++) {
        if (sameLetter(word[firstLetter], word[i])) return true;
    }

    return false;
}

vector<string> wordsWithRepeatedFirstLetter(const vector<string>& words) {
    vector<string> result;
    int i;

    for (i = 0; i < (int)words.size(); i++) {
        if (firstLetterAppearsAgain(words[i])) result.push_back(words[i]);
    }

    return result;
}

int getWordType(const string& word) {
    bool hasLetter = false;
    bool hasNumber = false;
    int i;

    for (i = 0; i < (int)word.length(); i++) {
        if (isLetter(word[i])) hasLetter = true;
        else if (isDigit(word[i])) hasNumber = true;
    }

    if (hasLetter && !hasNumber) return 1;
    if (!hasLetter && hasNumber) return 2;
    if (hasLetter && hasNumber) return 3;
    return 0;
}

vector<string> groupWords(const vector<string>& words) {
    vector<string> result;
    int i;

    for (i = 0; i < (int)words.size(); i++) {
        if (getWordType(words[i]) == 1) result.push_back(words[i]);
    }
    for (i = 0; i < (int)words.size(); i++) {
        if (getWordType(words[i]) == 2) result.push_back(words[i]);
    }
    for (i = 0; i < (int)words.size(); i++) {
        if (getWordType(words[i]) == 3) result.push_back(words[i]);
    }

    return result;
}

vector<string> capitalizeFirstLetter(const vector<string>& words) {
    vector<string> result = words;
    int i;
    int j;

    for (i = 0; i < (int)result.size(); i++) {
        for (j = 0; j < (int)result[i].length(); j++) {
            if (isLetter(result[i][j])) {
                result[i][j] = upperChar(result[i][j]);
                break;
            }
        }
    }

    return result;
}

void printWordLengths(const vector<string>& words) {
    int i;

    for (i = 0; i < (int)words.size(); i++) {
        cout << words[i] << " - " << words[i].length() << '\n';
    }
}

bool symbolIsInSet(char symbol, const string& set) {
    int i;

    for (i = 0; i < (int)set.length(); i++) {
        if (symbol == set[i]) return true;
        if (sameLetter(symbol, set[i])) return true;
    }

    return false;
}

string removeSymbolsFromWord(const string& word, const string& set) {
    string result;
    int i;

    for (i = 0; i < (int)word.length(); i++) {
        if (!symbolIsInSet(word[i], set)) result.push_back(word[i]);
    }

    return result;
}

vector<string> removeCharacters(const vector<string>& words, const string& set) {
    vector<string> result;
    int i;

    for (i = 0; i < (int)words.size(); i++) {
        result.push_back(removeSymbolsFromWord(words[i], set));
    }

    return result;
}

string replaceDigitsInWord(const string& word) {
    string result;
    int i;

    for (i = 0; i < (int)word.length(); i++) {
        if (isDigit(word[i]) && word[i] != '0') {
            result.push_back((char)('a' + word[i] - '1'));
        } else {
            result.push_back(word[i]);
        }
    }

    return result;
}

vector<string> replaceDigitsWithLetters(const vector<string>& words) {
    vector<string> result;
    int i;

    for (i = 0; i < (int)words.size(); i++) {
        result.push_back(replaceDigitsInWord(words[i]));
    }

    return result;
}

string moveDigitsInWord(const string& word) {
    string letters;
    string digits;
    int i;

    for (i = 0; i < (int)word.length(); i++) {
        if (isDigit(word[i])) digits.push_back(word[i]);
        else letters.push_back(word[i]);
    }

    return letters + digits;
}

vector<string> moveDigitsToEnd(const vector<string>& words) {
    vector<string> result;
    int i;

    for (i = 0; i < (int)words.size(); i++) {
        result.push_back(moveDigitsInWord(words[i]));
    }

    return result;
}

void printVertical(const vector<string>& words) {
    int i;
    int j;

    if (words.size() == 0) {
        cout << "Нет слов для вывода\n";
        return;
    }

    for (i = 0; i < (int)words.size(); i++) {
        for (j = 0; j < (int)words[i].length(); j++) {
            cout << words[i][j] << '\n';
        }
        if (i + 1 < (int)words.size()) cout << '\n';
    }
}

void printColumns(const vector<string>& words) {
    int count = (int)words.size();

    if (count == 0) {
        cout << "Нет слов для вывода\n";
        return;
    }

    int columns = 2;
    if (count > 10) columns = 3;

    int rows = (count + columns - 1) / columns;
    int columnWidth[3] = {0, 0, 0};
    int row;
    int column;
    int k;

    for (column = 0; column < columns; column++) {
        for (row = 0; row < rows; row++) {
            int index = row * columns + column;
            if (index < count && (int)words[index].length() > columnWidth[column]) {
                columnWidth[column] = (int)words[index].length();
            }
        }
    }

    for (row = 0; row < rows; row++) {
        int lastColumn = count - row * columns - 1;
        if (lastColumn >= columns) lastColumn = columns - 1;

        for (column = 0; column <= lastColumn; column++) {
            int index = row * columns + column;
            int spaces = columnWidth[column] - (int)words[index].length();

            for (k = 0; k < spaces; k++) cout << ' ';
            cout << words[index];
            if (column < lastColumn) cout << "  ";
        }

        cout << '\n';
    }
}

string toLowerCopy(const string& text) {
    string result;
    int i;

    for (i = 0; i < (int)text.length(); i++) {
        result.push_back(lowerChar(text[i]));
    }

    return result;
}

bool searchLengthsAllowed(const string& text, const string& pattern) {
    return (int)text.length() <= MAX_SEARCH_LENGTH &&
           (int)pattern.length() <= MAX_SEARCH_LENGTH;
}

vector<int> linearSearchAll(const string& text, const string& pattern) {
    vector<int> positions;
    int n = (int)text.length();
    int m = (int)pattern.length();
    int i;
    int j;

    if (m == 0 || m > n || !searchLengthsAllowed(text, pattern)) {
        return positions;
    }

    for (i = 0; i <= n - m; i++) {
        j = 0;
        while (j < m && text[i + j] == pattern[j]) j++;
        if (j == m) positions.push_back(i);
    }

    return positions;
}

vector<int> buildPrefixFunction(const string& pattern) {
    int m = (int)pattern.length();
    vector<int> prefix(m, 0);
    int i = 1;
    int matched = 0;

    while (i < m) {
        if (pattern[i] == pattern[matched]) {
            matched++;
            prefix[i] = matched;
            i++;
        } else if (matched > 0) {
            matched = prefix[matched - 1];
        } else {
            prefix[i] = 0;
            i++;
        }
    }

    return prefix;
}

vector<int> kmpSearchAll(const string& text, const string& pattern) {
    vector<int> positions;
    int n = (int)text.length();
    int m = (int)pattern.length();
    int i = 0;
    int j = 0;

    if (m == 0 || m > n || !searchLengthsAllowed(text, pattern)) {
        return positions;
    }

    vector<int> prefix = buildPrefixFunction(pattern);

    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;

            if (j == m) {
                positions.push_back(i - m);
                j = prefix[j - 1];
            }
        } else if (j > 0) {
            j = prefix[j - 1];
        } else {
            i++;
        }
    }

    return positions;
}

vector<int> buildGoodSuffixTable(const string& pattern) {
    int m = (int)pattern.length();
    vector<int> shift(m + 1, 0);
    vector<int> border(m + 1, 0);
    int i = m;
    int j = m + 1;

    border[m] = m + 1;

    while (i > 0) {
        while (j <= m && pattern[i - 1] != pattern[j - 1]) {
            if (shift[j] == 0) shift[j] = j - i;
            j = border[j];
        }

        i--;
        j--;
        border[i] = j;
    }

    j = border[0];

    for (i = 0; i <= m; i++) {
        if (shift[i] == 0) shift[i] = j;
        if (i == j) j = border[j];
    }

    if (shift[0] < 1) shift[0] = 1;
    return shift;
}

vector<int> boyerMooreSearchAll(const string& text, const string& pattern) {
    vector<int> positions;
    int n = (int)text.length();
    int m = (int)pattern.length();
    int lastOccurrence[256];
    int i;

    if (m == 0 || m > n || !searchLengthsAllowed(text, pattern)) {
        return positions;
    }

    for (i = 0; i < 256; i++) lastOccurrence[i] = -1;

    for (i = 0; i < m; i++) {
        unsigned char code = (unsigned char)pattern[i];
        lastOccurrence[code] = i;
    }

    vector<int> goodSuffix = buildGoodSuffixTable(pattern);
    int shift = 0;

    while (shift <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[shift + j]) j--;

        if (j < 0) {
            positions.push_back(shift);
            shift += goodSuffix[0];
        } else {
            unsigned char badSymbol = (unsigned char)text[shift + j];
            int badShift = j - lastOccurrence[badSymbol];
            int goodShift = goodSuffix[j + 1];

            if (badShift < 1) badShift = 1;
            if (goodShift > badShift) shift += goodShift;
            else shift += badShift;
        }
    }

    return positions;
}

bool positionsAreEqual(const vector<int>& first, const vector<int>& second) {
    int i;

    if (first.size() != second.size()) return false;

    for (i = 0; i < (int)first.size(); i++) {
        if (first[i] != second[i]) return false;
    }

    return true;
}

void printPositions(const vector<int>& positions) {
    int i;

    if (positions.size() == 0) {
        cout << "вхождений нет";
        return;
    }

    for (i = 0; i < (int)positions.size(); i++) {
        if (i > 0) cout << ", ";
        cout << positions[i] + 1;
    }
}

void promptSearch(int choice, const string& editedText) {
    string pattern;

    cout << "Поиск без учета регистра. Введите подстроку: ";
    if (!getline(cin, pattern)) return;

    if (pattern.length() == 0) {
        cout << "Пустая подстрока не ищется.\n";
        return;
    }

    if (!searchLengthsAllowed(editedText, pattern)) {
        cout << "Текст или образец слишком длинный для поиска.\n";
        return;
    }

    string searchText = toLowerCopy(editedText);
    string searchPattern = toLowerCopy(pattern);
    vector<int> linearPositions;
    vector<int> kmpPositions;
    vector<int> bmPositions;

    if (choice == 19 || choice == 22) {
        linearPositions = linearSearchAll(searchText, searchPattern);
        cout << "Линейный поиск: ";
        printPositions(linearPositions);
        cout << '\n';
    }

    if (choice == 20 || choice == 22) {
        kmpPositions = kmpSearchAll(searchText, searchPattern);
        cout << "КМП: ";
        printPositions(kmpPositions);
        cout << '\n';
    }

    if (choice == 21 || choice == 22) {
        bmPositions = boyerMooreSearchAll(searchText, searchPattern);
        cout << "Бойер-Мур: ";
        printPositions(bmPositions);
        cout << '\n';
    }

    if (choice == 22) {
        if (positionsAreEqual(linearPositions, kmpPositions) &&
            positionsAreEqual(linearPositions, bmPositions)) {
            cout << "Результаты трех алгоритмов совпадают.\n";
        } else {
            cout << "Результаты алгоритмов различаются.\n";
        }
    }
}

string generateTestText(int length, const string& alphabet) {
    string result;
    int alphabetLength = (int)alphabet.length();
    int i;

    if (alphabetLength == 0) return result;

    for (i = 0; i < length; i++) {
        result.push_back(alphabet[i % alphabetLength]);
    }

    return result;
}

double measureLinearTime(const string& text, const string& pattern, int iterations) {
    int i;
    volatile int checksum = 0;

    if (iterations <= 0) return 0.0;

    chrono::steady_clock::time_point startTime = chrono::steady_clock::now();

    for (i = 0; i < iterations; i++) {
        vector<int> positions = linearSearchAll(text, pattern);
        checksum = checksum + (int)positions.size();
    }

    chrono::steady_clock::time_point finishTime = chrono::steady_clock::now();
    chrono::duration<double, micro> elapsed = finishTime - startTime;
    return elapsed.count() / iterations;
}

double measureKmpTime(const string& text, const string& pattern, int iterations) {
    int i;
    volatile int checksum = 0;

    if (iterations <= 0) return 0.0;

    chrono::steady_clock::time_point startTime = chrono::steady_clock::now();

    for (i = 0; i < iterations; i++) {
        vector<int> positions = kmpSearchAll(text, pattern);
        checksum = checksum + (int)positions.size();
    }

    chrono::steady_clock::time_point finishTime = chrono::steady_clock::now();
    chrono::duration<double, micro> elapsed = finishTime - startTime;
    return elapsed.count() / iterations;
}

double measureBoyerMooreTime(const string& text, const string& pattern, int iterations) {
    int i;
    volatile int checksum = 0;

    if (iterations <= 0) return 0.0;

    chrono::steady_clock::time_point startTime = chrono::steady_clock::now();

    for (i = 0; i < iterations; i++) {
        vector<int> positions = boyerMooreSearchAll(text, pattern);
        checksum = checksum + (int)positions.size();
    }

    chrono::steady_clock::time_point finishTime = chrono::steady_clock::now();
    chrono::duration<double, micro> elapsed = finishTime - startTime;
    return elapsed.count() / iterations;
}

void runBenchmarkCase(const string& caseName, const string& text,
                      const string& pattern, int iterations) {
    vector<int> linearPositions = linearSearchAll(text, pattern);
    vector<int> kmpPositions = kmpSearchAll(text, pattern);
    vector<int> bmPositions = boyerMooreSearchAll(text, pattern);
    bool same = positionsAreEqual(linearPositions, kmpPositions) &&
                positionsAreEqual(linearPositions, bmPositions);

    double linearTime = measureLinearTime(text, pattern, iterations);
    double kmpTime = measureKmpTime(text, pattern, iterations);
    double bmTime = measureBoyerMooreTime(text, pattern, iterations);

    cout << left << setw(10) << caseName
         << right << setw(8) << text.length()
         << setw(9) << pattern.length()
         << setw(9) << iterations
         << setw(12) << linearTime
         << setw(12) << kmpTime
         << setw(12) << bmTime
         << setw(11) << linearPositions.size()
         << setw(9) << (same ? "OK" : "РАЗНЫЕ") << '\n';
}

void runBenchmarks() {
    cout << "\nСреднее время одного поиска, микросекунды:\n";
    cout << left << setw(10) << "Текст"
         << right << setw(8) << "Длина"
         << setw(9) << "Образец"
         << setw(9) << "Повторы"
         << setw(12) << "Линейный"
         << setw(12) << "КМП"
         << setw(12) << "Бойер-Мур"
         << setw(11) << "Вхождений"
         << setw(9) << "Проверка" << '\n';

    cout << fixed << setprecision(3);

    string shortText = generateTestText(2000, "abcdefghij");
    string shortPattern = "abc";
    runBenchmarkCase("Короткий", shortText, shortPattern, 1000);

    string middleText = generateTestText(20000, "abcdefghijklmnopqrstuvwxyz0123456789");
    string middlePattern = "xyz012";
    runBenchmarkCase("Средний", middleText, middlePattern, 100);

    string longText = generateTestText(80000, "0123456789abcdefghijklmnopqrstuvwxyz");
    string longPattern = "uvwxyz012345";
    runBenchmarkCase("Длинный", longText, longPattern, 1000);

    string worstText = generateTestText(10000, "a");
    string worstPattern = "aaaaaaaaaaaaaaaaaaaab";
    runBenchmarkCase("Худший", worstText, worstPattern, 100);
}

void showFinalSummary() {
    cout << "\n========== ИТОГОВЫЕ СВЕДЕНИЯ ==========\n";
    cout << "1. Наивный поиск проверяет образец с каждой возможной позиции.\n";
    cout << "2. КМП использует префикс-функцию, чтобы не повторять сравнения.\n";
    cout << "3. Бойер-Мур сравнивает справа налево и использует две таблицы сдвигов.\n";
    cout << "4. Все алгоритмы находят все вхождения, включая пересекающиеся.\n";

    runBenchmarks();

    cout << "\nВыводы:\n";
    cout << "- Наивный поиск проще всего понять, но он повторяет часть сравнений.\n";
    cout << "- КМП использует совпадающие префиксы и суффиксы образца.\n";
    cout << "- Бойер-Мур может пропускать несколько позиций за один шаг.\n";
    cout << "- Время зависит от длины текста, образца и содержимого строки.\n";
    cout << "=======================================\n";
}

bool wordsAreEqualManual(const string& first, const string& second) {
    int i;

    if (first.length() != second.length()) return false;

    for (i = 0; i < (int)first.length(); i++) {
        if (lowerChar(first[i]) != lowerChar(second[i])) return false;
    }

    return true;
}

vector<string> removeDuplicates(const vector<string>& words) {
    vector<string> result;
    int i;
    int j;

    for (i = 0; i < (int)words.size(); i++) {
        bool alreadyExists = false;

        for (j = 0; j < (int)result.size(); j++) {
            if (wordsAreEqualManual(words[i], result[j])) {
                alreadyExists = true;
                break;
            }
        }

        if (!alreadyExists) result.push_back(words[i]);
    }

    return result;
}

void showDuplicateRemoval(const vector<string>& words) {
    cout << "\nВариант №2. Удаление дубликатов слов.\n";
    cout << "Исходная последовательность: ";
    printWords(words);

    vector<string> uniqueWords = removeDuplicates(words);

    cout << "Новая последовательность: ";
    printWords(uniqueWords);
}

int readInteger(const string& prompt) {
    string line;
    int value = 0;
    int i = 0;
    int end;

    cout << prompt;
    if (!getline(cin, line)) return -1;

    while (i < (int)line.length() && isSpaceSymbol(line[i])) i++;
    end = (int)line.length() - 1;
    while (end >= i && isSpaceSymbol(line[end])) end--;

    if (i > end) return -1;

    for (; i <= end; i++) {
        if (!isDigit(line[i])) return -1;
        int digit = line[i] - '0';

        if (value > (10000 - digit) / 10) return -1;
        value = value * 10 + digit;
    }

    return value;
}

bool readSourceText(string& source) {
    int mode = readInteger("Выберите ввод: 1 - клавиатура, 2 - файл: ");

    if (mode == 1) {
        cout << "Введите текст одной строкой: ";
        if (!getline(cin, source)) return false;
        return true;
    }

    if (mode == 2) {
        string fileName;
        cout << "Введите путь к файлу: ";
        if (!getline(cin, fileName)) return false;

        ifstream inputFile(fileName.c_str());
        if (!inputFile.is_open()) {
            cout << "Не удалось открыть файл.\n";
            return false;
        }

        string line;
        bool firstLine = true;
        source = "";

        while (getline(inputFile, line)) {
            if (!firstLine) source.push_back(' ');
            source += line;
            firstLine = false;
        }

        inputFile.close();
        return true;
    }

    cout << "Введите 1 или 2.\n";
    return false;
}

bool loadData(string& sourceText, string& editedText, vector<string>& words) {
    string newSource;

    if (!readSourceText(newSource)) return false;

    int last = (int)newSource.length() - 1;
    while (last >= 0 && isSpaceSymbol(newSource[last])) last--;

    if (last < 0 || newSource[last] != '.') {
        cout << "В конце текста должна стоять точка.\n";
        return false;
    }

    string newEdited = editText(newSource);
    vector<string> newWords = splitWords(newEdited);

    if (newWords.size() == 0) {
        cout << "В тексте не найдено ни одного слова.\n";
        return false;
    }

    if (newWords.size() > MAX_WORDS) {
        cout << "В тексте больше 50 слов. Требуется от 1 до 50 слов.\n";
        return false;
    }

    int i;
    for (i = 0; i < (int)newWords.size(); i++) {
        int wordLength = (int)newWords[i].length();
        if (wordLength < 1 || wordLength > MAX_WORD_LENGTH) {
            cout << "Слово \"" << newWords[i]
                 << "\" имеет недопустимую длину (нужно 1-10).\n";
            return false;
        }
    }

    sourceText = newSource;
    editedText = newEdited;
    words = newWords;

    cout << "Текст загружен. Количество слов: " << words.size() << '\n';
    return true;
}

void promptRemoval(const vector<string>& words) {
    string toRemove;

    cout << "Введите буквы и цифры для удаления: ";
    if (getline(cin, toRemove)) {
        printWords(removeCharacters(words, toRemove));
    }
}

void printMenu() {
    cout << "\n========== МЕНЮ ЛАБОРАТОРНОЙ РАБОТЫ ==========\n";
    cout << "1. Ввести новый текст\n";
    cout << "2. Убрать лишние пробелы\n";
    cout << "3. Убрать лишние знаки препинания\n";
    cout << "4. Исправить регистр\n";
    cout << "5. Отредактировать текст целиком\n";
    cout << "6. Обратный порядок слов\n";
    cout << "7. Алфавитный порядок слов\n";
    cout << "8. Слова без цифр\n";
    cout << "9. Слова с повторяющимися буквами\n";
    cout << "10. Слова с повтором первой буквы\n";
    cout << "11. Группировка слов по типу\n";
    cout << "12. Сделать первую букву заглавной\n";
    cout << "13. Вывести длины слов\n";
    cout << "14. Удалить заданные символы\n";
    cout << "15. Заменить цифры буквами\n";
    cout << "16. Перенести цифры в конец слова\n";
    cout << "17. Вывести слова вертикально\n";
    cout << "18. Вывести слова в колонках\n";
    cout << "19. Линейный поиск\n";
    cout << "20. Поиск КМП\n";
    cout << "21. Поиск Бойера-Мура\n";
    cout << "22. Поиск всеми тремя алгоритмами\n";
    cout << "23. Итоговое описание, замеры и выводы\n";
    cout << "24. Индивидуальное задание: удалить дубликаты\n";
    cout << "0. Выход\n";
    cout << "==============================================\n";
}

void runTextOperation(int choice, const string& sourceText,
                      const string& editedText, const vector<string>& words) {
    switch (choice) {
        case 2:
            cout << removeExtraSpaces(sourceText) << '\n';
            break;
        case 3:
            cout << removeExtraPunctuation(sourceText) << '\n';
            break;
        case 4:
            cout << fixCase(sourceText) << '\n';
            break;
        case 5:
            cout << editedText << '\n';
            break;
        case 6:
            printWords(reverseWords(words));
            break;
        case 7:
            printWords(sortWords(words));
            break;
        case 8:
            printWords(wordsWithoutDigits(words));
            break;
        case 9:
            printWords(wordsWithRepeatedLetters(words));
            break;
        case 10:
            printWords(wordsWithRepeatedFirstLetter(words));
            break;
        case 11:
            printWords(groupWords(words));
            break;
        case 12:
            printWords(capitalizeFirstLetter(words));
            break;
        case 13:
            printWordLengths(words);
            break;
        case 14:
            promptRemoval(words);
            break;
        case 15:
            printWords(replaceDigitsWithLetters(words));
            break;
        case 16:
            printWords(moveDigitsToEnd(words));
            break;
        case 17:
            printVertical(words);
            break;
        case 18:
            printColumns(words);
            break;
        case 19:
        case 20:
        case 21:
        case 22:
            promptSearch(choice, editedText);
            break;
        case 24:
            showDuplicateRemoval(words);
            break;
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    string sourceText;
    string editedText;
    vector<string> words;
    bool dataLoaded = false;
    bool summaryShown = false;
    bool programWorks = true;

    while (programWorks) {
        printMenu();
        int choice = readInteger("Выберите пункт меню: ");

        if (!cin) break;

        if (choice == 0) {
            programWorks = false;
        } else if (choice == 1) {
            dataLoaded = loadData(sourceText, editedText, words);
        } else if (choice == 23) {
            showFinalSummary();
            summaryShown = true;
        } else if ((choice >= 2 && choice <= 22) || choice == 24) {
            if (!dataLoaded) {
                cout << "Сначала введите текст через пункт 1.\n";
            } else {
                runTextOperation(choice, sourceText, editedText, words);
            }
        } else {
            cout << "Неизвестный пункт меню.\n";
        }
    }

    if (!summaryShown) showFinalSummary();

    cout << "\nПрограмма завершена.\n";
    return 0;
}
