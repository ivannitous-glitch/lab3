#include <iostream>
#include <string>
#include <locale>
#include "routeCipher.h"

using namespace std;

void check_route(const wstring& text, const int key)
{
    try {
        wstring cipherText;
        wstring decryptedText;
        routeCipher cipher(key);
        cipherText = cipher.encrypt(text);
        decryptedText = cipher.decrypt(cipherText);
        
        wcout << L"КЛЮЧ=" << key << endl;
        wcout << L"ТЕКСТ=" << text << endl;
        wcout << L"ЗАШИФРОВАННЫЙ=" << cipherText << endl;
        wcout << L"РАСШИФРОВАННЫЙ=" << decryptedText << endl;
        
        wstring text_no_spaces, decrypted_no_spaces;
        for (wchar_t c : text) if (iswalpha(c)) text_no_spaces += towupper(c);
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
    locale::global(locale("ru_RU.utf8"));
    wcout.imbue(locale());

    
    // 1. Корректные данные
    check_route(L"ПРИВЕТМИР", 3);
    
    // 2. Отрицательное количество столбцов 
    check_route(L"ПРИВЕТ", -2);
    
    // 3. Нулевое количество столбцов
    check_route(L"ПРИВЕТ", 0);
    
    // 4. Один столбец
    check_route(L"ПРИВЕТ", 1);
    
    // 5. Пустой текст
    check_route(L"", 3);
    
    // 6. Текст с пробелами и цифрами 
    check_route(L"ПРИВЕТ 123 МИР", 4);

    return 0;
}