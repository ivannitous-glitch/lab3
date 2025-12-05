#include <iostream>
#include <locale>
#include <codecvt>
#include "modAlphaCipher.h"

using namespace std;

void check(const wstring& Text, const wstring& key, const bool destructCipherText=false)
{
    try {
        wstring cipherText;
        wstring decryptedText;
        modAlphaCipher cipher(key);
        cipherText = cipher.encrypt(Text);
        

            
        decryptedText = cipher.decrypt(cipherText);
        
        wcout << L"КЛЮЧ=" << key << endl;
        wcout << L"ТЕКСТ=" << Text << endl;
        wcout << L"ЗАШИФРОВАННЫЙ=" << cipherText << endl;
        wcout << L"РАСШИФРОВАННЫЙ=" << decryptedText << endl;
        
        wstring text_no_spaces, decrypted_no_spaces;
        for (wchar_t c : Text) if (iswalpha(c)) text_no_spaces += towupper(c);
        for (wchar_t c : decryptedText) if (iswalpha(c)) decrypted_no_spaces += c;
        
        if (text_no_spaces == decrypted_no_spaces)
            wcout << L"Ok\n";
        else
            wcout << L"Err\n";
            
    } catch (const cipher_error & e) {
        wcout << L"Error: " << e.what() << endl;
    }
    wcout << L"-------------------" << endl;
}

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    std::locale::global(std::locale("ru_RU.UTF-8"));
    std::wcout.imbue(std::locale("ru_RU.UTF-8"));

    
    // 1. Корректные данные 
    check(L"ПРИВЕТ", L"ключ");
    
    // 2. Пустой ключ 
    check(L"ПРИВЕТ", L"");
    
    // 3. Ключ с цифрами 
    check(L"ПРИВЕТ", L"КЛЮЧ123");
    
    // 4. Пустой текст 
    check(L"", L"КЛЮЧ");
    
    // 5. Текст с пробелами и цифрами 
    check(L"ПРИВЕТ 123 МИР", L"ШИФР");
    

    return 0;
}