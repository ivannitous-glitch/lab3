#include <UnitTest++/UnitTest++.h>
#include "routeCipher.h"
#include <iostream>
#include <locale>
#include <codecvt>
#include <string>

using namespace std;

string ws2s(const wstring& wstr) {
    wstring_convert<codecvt_utf8<wchar_t>> conv;
    return conv.to_bytes(wstr);
}


struct Key3Fixture {
    routeCipher* cipher;
    
    Key3Fixture() {
        cipher = new routeCipher(3);
    }
    
    ~Key3Fixture() {
        delete cipher;
    }
};

SUITE(ConstructorTest)
{
    TEST(ValidKey) {
        routeCipher cipher(3);
        CHECK(true);
    }
    
    TEST(LongKey) {
        routeCipher cipher(10);
        wstring result = cipher.encrypt(L"ABCDEF");
        CHECK_EQUAL("FEDCBA", ws2s(result));
    }
    
    TEST(NegativeKey) {
        CHECK_THROW(routeCipher(-2), cipher_error);
    }
    
    TEST(ZeroKey) {
        CHECK_THROW(routeCipher(0), cipher_error);
    }
    
    TEST(KeyOne) {
        CHECK_THROW(routeCipher(1), cipher_error);
    }
}

SUITE(EncryptTest)
{
    TEST_FIXTURE(Key3Fixture, ValidText) {
        wstring result = cipher->encrypt(L"ABCDEFGHI");
        CHECK_EQUAL("CFIBEHADG", ws2s(result));
    }
    
    TEST_FIXTURE(Key3Fixture, TextWithSpaces) {
        wstring result = cipher->encrypt(L"A B C D E F G H I");
        CHECK_EQUAL("CFIBEHADG", ws2s(result));
    }
    
    TEST_FIXTURE(Key3Fixture, TextWithDigits) {
        wstring result = cipher->encrypt(L"A1B2C3D4E5F6G7H8I9");
        CHECK_EQUAL("CFIBEHADG", ws2s(result));
    }
    
    TEST_FIXTURE(Key3Fixture, LowerCaseText) {
        wstring result = cipher->encrypt(L"abcdefghi");
        CHECK_EQUAL("CFIBEHADG", ws2s(result));
    }
    
    TEST_FIXTURE(Key3Fixture, EmptyText) {
        CHECK_THROW(cipher->encrypt(L""), cipher_error);
    }
    
    TEST_FIXTURE(Key3Fixture, NoAlphaText) {
        CHECK_THROW(cipher->encrypt(L"123 !!!"), cipher_error);
    }
    
    TEST(IncompleteTable) {
        routeCipher cipher4(4);
        wstring result = cipher4.encrypt(L"ABCDEFGHIJK");
        CHECK_EQUAL("DHCGKBFJAEI", ws2s(result));
    }
}

SUITE(DecryptTest)
{
    TEST_FIXTURE(Key3Fixture, ValidCipherText) {
        wstring encrypted = cipher->encrypt(L"HELLOWORLD");
        wstring decrypted = cipher->decrypt(encrypted);
        CHECK_EQUAL("HELLOWORLD", ws2s(decrypted));
    }
    
    TEST_FIXTURE(Key3Fixture, CipherTextWithSpaces) {
        CHECK_THROW(cipher->decrypt(L"HEL LO"), cipher_error);
    }
    
    TEST_FIXTURE(Key3Fixture, CipherTextWithDigits) {
        CHECK_THROW(cipher->decrypt(L"HELLO123"), cipher_error);
    }
    
    TEST_FIXTURE(Key3Fixture, LowerCaseCipherText) {

        
        wstring encrypted = cipher->encrypt(L"HELLO");
        wstring lower;
        for (wchar_t c : encrypted) {
            lower += towlower(c);
        }
        
        wstring decrypted = cipher->decrypt(lower);
        
        wstring upper_decrypted;
        for (wchar_t c : decrypted) {
            upper_decrypted += towupper(c);
        }
        CHECK_EQUAL("HELLO", ws2s(upper_decrypted));
    }
    
    TEST_FIXTURE(Key3Fixture, EmptyCipherText) {
        CHECK_THROW(cipher->decrypt(L""), cipher_error);
    }
    
    TEST(IncompleteTableDecrypt) {
        routeCipher cipher4(4);
        wstring encrypted = cipher4.encrypt(L"TESTMESSAGE");
        wstring decrypted = cipher4.decrypt(encrypted);
        CHECK_EQUAL("TESTMESSAGE", ws2s(decrypted));
    }
    
    TEST_FIXTURE(Key3Fixture, MixedCaseCipherText) {
        wstring encrypted = cipher->encrypt(L"HELLO");
        wstring mixed = encrypted;
        if (!mixed.empty()) {
            mixed[0] = towlower(mixed[0]);  
        }
        
        wstring decrypted = cipher->decrypt(mixed);
        
        wstring upper_decrypted;
        for (wchar_t c : decrypted) {
            upper_decrypted += towupper(c);
        }
        CHECK_EQUAL("HELLO", ws2s(upper_decrypted));
    }
}

SUITE(IntegrationTest)
{
    TEST(EncryptDecryptConsistency) {
        routeCipher cipher(5);
        wstring original = L"SIMPLETESTMESSAGE";
        wstring encrypted = cipher.encrypt(original);
        wstring decrypted = cipher.decrypt(encrypted);
        
        wstring clean_original;
        for (wchar_t c : original) {
            if (iswalpha(c)) clean_original += towupper(c);
        }
        
        CHECK_EQUAL(ws2s(clean_original), ws2s(decrypted));
    }
    
    TEST(DifferentKeysConsistency) {
        bool all_passed = true;
        for (int key = 2; key <= 6; key++) {
            routeCipher cipher(key);
            wstring original = L"TESTMESSAGE";
            wstring encrypted = cipher.encrypt(original);
            wstring decrypted = cipher.decrypt(encrypted);
            
            wstring clean_original;
            for (wchar_t c : original) {
                if (iswalpha(c)) clean_original += towupper(c);
            }
            
            if (clean_original != decrypted) {
                all_passed = false;
                break;
            }
        }
        CHECK(all_passed);
    }
    
    TEST(RussianText) {
        routeCipher cipher(3);
        wstring original = L"ПРИВЕТМИР";
        wstring encrypted = cipher.encrypt(original);
        wstring decrypted = cipher.decrypt(encrypted);
        
        wstring clean_original;
        for (wchar_t c : original) {
            if (iswalpha(c)) clean_original += towupper(c);
        }
        
        CHECK_EQUAL(ws2s(clean_original), ws2s(decrypted));
    }
}

SUITE(EdgeCaseTests)
{
    TEST(TextShorterThanKey) {
        routeCipher cipher(5);
        wstring original = L"ABC";
        wstring encrypted = cipher.encrypt(original);
        wstring decrypted = cipher.decrypt(encrypted);
        
        wstring clean_original;
        for (wchar_t c : original) {
            if (iswalpha(c)) clean_original += towupper(c);
        }
        
        CHECK_EQUAL(ws2s(clean_original), ws2s(decrypted));
    }
    
    TEST(TextEqualKeyLength) {
        routeCipher cipher(4);
        wstring original = L"ABCD";
        wstring encrypted = cipher.encrypt(original);
        wstring decrypted = cipher.decrypt(encrypted);
        
        CHECK_EQUAL("ABCD", ws2s(decrypted));
    }
    
    TEST(TextWithSpecialChars) {
        routeCipher cipher(3);
        wstring original = L"HELLO, WORLD! 123";
        wstring encrypted = cipher.encrypt(original);
        wstring decrypted = cipher.decrypt(encrypted);
        
        CHECK_EQUAL("HELLOWORLD", ws2s(decrypted));
    }
    
    TEST(SingleCharacter) {
        routeCipher cipher(3);
        wstring original = L"A";
        wstring encrypted = cipher.encrypt(original);
        wstring decrypted = cipher.decrypt(encrypted);
        
        CHECK_EQUAL("A", ws2s(decrypted));
    }
    
    TEST(OnlyNonAlphaCharacters) {
        routeCipher cipher(3);
        CHECK_THROW(cipher.encrypt(L"123 !@#"), cipher_error);
    }
}

int main(int argc, char** argv)
{
    locale::global(locale("ru_RU.utf8"));
    return UnitTest::RunAllTests();
}