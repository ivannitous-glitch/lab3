#include "modAlphaCipher.h"
#include <algorithm>
#include <locale>
#include <codecvt>
#include <cctype>

bool isRussianAlpha(wchar_t c) {
    return (c >= L'А' && c <= L'Я') || 
           (c >= L'а' && c <= L'я') ||
           c == L'Ё' || c == L'ё';
}

wchar_t toRussianUpper(wchar_t c) {
    if (c >= L'а' && c <= L'я') {
        return L'А' + (c - L'а');
    } else if (c == L'ё') {
        return L'Ё';
    }
    return c;
}

modAlphaCipher::modAlphaCipher(const std::wstring& skey)
{
    for (size_t i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    key = convert(getValidKey(skey));
}

std::wstring modAlphaCipher::encrypt(const std::wstring& open_text)
{
    std::vector<int> work = convert(getValidOpenText(open_text));
    
    for (size_t i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % numAlpha.size();
    }
    
    return convert(work);
}

std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text)
{
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    
    for (size_t i = 0; i < work.size(); i++) {
        work[i] = (work[i] + numAlpha.size() - key[i % key.size()]) % numAlpha.size();
    }
    
    return convert(work);
}

std::wstring modAlphaCipher::getValidKey(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty key");
    
    std::wstring tmp(s);
    for (auto & c:tmp) {
        if (!isRussianAlpha(c))
            throw cipher_error("Invalid key");
        c = toRussianUpper(c);
    }
    return tmp;
}

std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s)
{
    std::wstring tmp;
    for (auto c:s) {
        if (isRussianAlpha(c)) {
            tmp.push_back(toRussianUpper(c));
        }
    }
    if (tmp.empty())
        throw cipher_error("Empty open text");
    return tmp;
}

std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty cipher text");
    
    for (auto c:s) {
        // Проверяем, что символ - русская заглавная буква
        if (!((c >= L'А' && c <= L'Я') || c == L'Ё'))
            throw cipher_error("Invalid cipher text");
    }
    return s;
}

std::vector<int> modAlphaCipher::convert(const std::wstring& s)
{
    std::vector<int> result;
    for (wchar_t c : s) {
        if (alphaNum.find(c) != alphaNum.end()) {
            result.push_back(alphaNum[c]);
        } else {
            result.push_back(0);
        }
    }
    return result;
}

std::wstring modAlphaCipher::convert(const std::vector<int>& v)
{
    std::wstring result;
    for (int i : v) {
        if (i >= 0 && i < (int)numAlpha.size()) {
            result += numAlpha[i];
        } else {
            result += L'?';
        }
    }
    return result;
}