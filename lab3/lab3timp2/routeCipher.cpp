#include "routeCipher.h"
#include <algorithm>
#include <cctype>
#include <locale>

routeCipher::routeCipher(int cols) : columns(getValidKey(cols)) {}

int routeCipher::getValidKey(const int key)
{
    if (key <= 0)
        throw cipher_error("Invalid key: number of columns must be positive > 0");
    if (key == 1)
        throw cipher_error("Weak key: only one column provides no encryption");
    return key;
}

std::wstring routeCipher::getValidOpenText(const std::wstring& s)
{
    std::wstring tmp;
    for (auto c:s) {
        if (iswalpha(c)) {
            if (iswlower(c))
                tmp.push_back(towupper(c));
            else
                tmp.push_back(c);
        }
    }
    if (tmp.empty())
        throw cipher_error("Empty open text");
    return tmp;
}

std::wstring routeCipher::getValidCipherText(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty cipher text");
    
    for (auto c:s) {
        if (!iswalpha(c))
            throw cipher_error("Invalid cipher text: must contain only letters");
    }
    return s;
}

std::wstring toUpper(const std::wstring& text) {
    std::wstring result = text;
    std::locale loc("ru_RU.UTF-8");
    for (wchar_t& c : result) {
        c = std::toupper(c, loc);
    }
    return result;
}

std::wstring routeCipher::prepareText(const std::wstring& text)
{
    std::wstring result;
    std::wstring upperText = toUpper(text);
    
    for (wchar_t c : upperText) {
        if (c != L' ') {
            result += c;
        }
    }
    return result;
}

std::vector<std::vector<wchar_t>> routeCipher::createTable(const std::wstring& text, int cols)
{
    int length = text.length();
    int rows = (length + cols - 1) / cols;
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(cols, L' '));

    int index = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (index < length) {
                table[i][j] = text[index++];
            }
        }
    }
    return table;
}

std::wstring routeCipher::readEncrypted(const std::vector<std::vector<wchar_t>>& table, int cols)
{
    int rows = table.size();
    std::wstring result;
    for (int j = cols - 1; j >= 0; j--) {
        for (int i = 0; i < rows; i++) {
            if (table[i][j] != L' ') {
                result += table[i][j];
            }
        }
    }
    return result;
}

std::wstring routeCipher::readDecrypted(const std::vector<std::vector<wchar_t>>& table, int cols)
{
    int rows = table.size();
    std::wstring result;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (table[i][j] != L' ') {
                result += table[i][j];
            }
        }
    }
    return result;
}

std::wstring routeCipher::encrypt(const std::wstring& text)
{
    std::wstring prepared = getValidOpenText(text);
    auto table = createTable(prepared, columns);
    return readEncrypted(table, columns);
}

std::wstring routeCipher::decrypt(const std::wstring& text)
{
    std::wstring prepared = getValidCipherText(text);
    int length = prepared.length();
    int rows = (length + columns - 1) / columns;

    int extras = length % columns; 
    std::vector<int> heights(columns, rows);
    if (extras != 0) {
        for (int j = 0; j < columns; ++j) {
            heights[j] = (j < extras) ? rows : (rows - 1);
        }
    }

    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(columns, L' '));
    int index = 0;

    for (int j = columns - 1; j >= 0; j--) {
        int h = heights[j];
        for (int i = 0; i < h; i++) {
            if (index < length) {
                table[i][j] = prepared[index++];
            }
        }
    }
    return readDecrypted(table, columns);
}