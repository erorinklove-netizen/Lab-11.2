#include "pch.h"
#include "CppUnitTest.h"
#include "D:\education\Lab 11.2\Lab 11.2.cpp" // Шлях до вашого основного файлу з функціями

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			// 1. Створюємо тестовий файл
			const char* filename = "test_data.dat";
			std::ofstream f(filename, std::ios::binary);

			Student testStudents[3];

			// Студент 1: Фізика 5 (Підходить)
			testStudents[0].physicsGrade = 5;

			// Студент 2: Фізика 4 (Підходить)
			testStudents[1].physicsGrade = 4;

			// Студент 3: Фізика 3 (Не підходить)
			testStudents[2].physicsGrade = 3;

			for (int i = 0; i < 3; i++) {
				f.write((char*)&testStudents[i], sizeof(Student));
			}
			f.close();

			// 2. Викликаємо вашу функцію
			// Очікуємо 2 з 3 = 66.666%
			double result = calculatePhysicsPercentage(filename);

			// 3. Перевіряємо результат (з точністю до 0.01)
			Assert::AreEqual(66.67, result, 0.01);

			// Прибираємо за собою
			remove(filename);
		}
	};
}