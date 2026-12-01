#include "pch.h"
#include "CppUnitTest.h"
#include <stdio.h>

#define UNIT_TESTING
#include "Lab_11_1_C.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest111C
{
    TEST_CLASS(UnitTest111C)
    {
    public:
        // Тест 1: перевірка функції HasPatternInLine на збіг і його відсутність
        TEST_METHOD(TestHasPatternInLine)
        {
            int pos = 0;

            // "n*o": s[0]='n', s[1]='*', s[2]='o' -> j = 2 (у 1-індексації)
            Assert::IsTrue(HasPatternInLine("n*o", &pos));
            Assert::AreEqual(2, pos);

            // "abcn1oxy": 'n' на поз. 4, 'o' на поз. 6 -> j = 5
            Assert::IsTrue(HasPatternInLine("abcn1oxy\n", &pos));
            Assert::AreEqual(5, pos);

            // Сусідні "no" (відстань 0) НЕ задовольняють s[j-1]='n', s[j+1]='o'
            Assert::IsFalse(HasPatternInLine("no", &pos));
            Assert::IsFalse(HasPatternInLine("hello world", &pos));
            Assert::IsFalse(HasPatternInLine("", &pos));
        }

        // Тест 2: пошук у файлі, де шукана комбінація у 2-му рядку
        TEST_METHOD(TestFindNOInFileFound)
        {
            const char* testFile = "test_found_11_1.txt";
            FILE* f = nullptr;
            fopen_s(&f, testFile, "w");
            Assert::IsNotNull(f);
            fputs("first simple line without match\n", f);
            fputs("data n7o test\n", f); // "n7o" -> j = 7 (1-індексація)
            fclose(f);

            int foundLine = 0;
            int foundPos = 0;
            bool res = FindNOInFile(testFile, &foundLine, &foundPos);

            Assert::IsTrue(res);
            Assert::AreEqual(2, foundLine);
            Assert::AreEqual(7, foundPos);

            remove(testFile);
        }

        // Тест 3: перевірка файлу без збігів та неіснуючого файлу
        TEST_METHOD(TestFindNOInFileNotFoundAndMissing)
        {
            const char* testFile = "test_empty_11_1.txt";
            FILE* f = nullptr;
            fopen_s(&f, testFile, "w");
            Assert::IsNotNull(f);
            fputs("none\nnormal\nonly\n", f);
            fclose(f);

            int line = -1, pos = -1;
            Assert::IsFalse(FindNOInFile(testFile, &line, &pos));
            Assert::IsFalse(FindNOInFile("nonexistent_file_xyz.txt", &line, &pos));

            remove(testFile);
        }
    };
}
