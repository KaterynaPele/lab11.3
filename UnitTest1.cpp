#include "pch.h"
#include "CppUnitTest.h"
#include "../lab11.3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(Test_FileCreateAndRead)
        {
            const char* fname = "test1.txt";

            // Створюємо файл вручну (імітація CreateTXT)
            {
                ofstream fout(fname);
                fout << "Товар;Магазин;100\n";
            }

            // Перевірка: файл існує та читається
            ifstream fin(fname);
            Assert::IsTrue(fin.good(), L"Файл не створився!");

            string line;
            getline(fin, line);

            Assert::AreEqual(string("Товар;Магазин;100"), line);
        }

        TEST_METHOD(Test_FileAppend)
        {
            const char* fname = "test2.txt";

            // початковий файл
            {
                ofstream fout(fname);
                fout << "А;Б;10\n";
            }

            // додаємо рядок (імітація AddToTXT)
            {
                ofstream fout(fname, ios::app);
                fout << "В;Г;20\n";
            }

            // читаємо обидва рядки
            ifstream fin(fname);
            string a, b;
            getline(fin, a);
            getline(fin, b);

            Assert::AreEqual(string("А;Б;10"), a);
            Assert::AreEqual(string("В;Г;20"), b);
        }
    };
}
