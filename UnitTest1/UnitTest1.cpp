#include "pch.h"
#include "CppUnitTest.h"
#include "../lab3.5/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestPushAndPop)
		{
			Node* stack = nullptr;
			Point p1 = { 1.5, 2.5 };
			Point p2 = { 3.0, 4.0 };

			push(stack, p1);
			push(stack, p2);

			Point poppedPoint;

			bool isPopped1 = pop(stack, poppedPoint);
			Assert::IsTrue(isPopped1);
			Assert::AreEqual(3.0, poppedPoint.x);
			Assert::AreEqual(4.0, poppedPoint.y);

			bool isPopped2 = pop(stack, poppedPoint);
			Assert::IsTrue(isPopped2);
			Assert::AreEqual(1.5, poppedPoint.x);
			Assert::AreEqual(2.5, poppedPoint.y);

			// Третя спроба зняти елемент з порожнього стеку має повернути false
			bool isPopped3 = pop(stack, poppedPoint);
			Assert::IsFalse(isPopped3);
		}

		// 2. Тестуємо логіку розрахунку центру мас
		TEST_METHOD(TestCalculateCenterOfMass_ValidData)
		{
			// Arrange
			Node* stack = nullptr;
			// Створюємо квадрат з точок (0,0), (0,4), (4,0), (4,4). Центр має бути рівно по центру: (2,2)
			push(stack, { 0.0, 0.0 });
			push(stack, { 0.0, 4.0 });
			push(stack, { 4.0, 0.0 });
			push(stack, { 4.0, 4.0 });

			Point centerOfMass;

			// Act
			bool success = calculateCenterOfMass(stack, centerOfMass);

			// Assert
			Assert::IsTrue(success, L"Функція мала б повернути true для непорожнього стеку.");
			Assert::AreEqual(2.0, centerOfMass.x, L"Координата X розрахована неправильно.");
			Assert::AreEqual(2.0, centerOfMass.y, L"Координата Y розрахована неправильно.");

			// Перевіряємо, чи зберігся вміст стеку після розрахунків
			Point temp;
			bool isStackPreserved = pop(stack, temp);
			Assert::IsTrue(isStackPreserved, L"Стек не мав залишитися порожнім після розрахунку.");

			// Очищаємо залишки пам'яті
			clearStack(stack);
		}

		// 3. Тестуємо розрахунок, якщо стек порожній
		TEST_METHOD(TestCalculateCenterOfMass_EmptyStack)
		{
			// Arrange
			Node* emptyStack = nullptr;
			Point centerOfMass = { -999.0, -999.0 }; // Початкові рандомні значення

			// Act
			bool success = calculateCenterOfMass(emptyStack, centerOfMass);

			// Assert
			Assert::IsFalse(success, L"Функція мала б повернути false для порожнього стеку.");
			// Значення не мали змінитися
			Assert::AreEqual(-999.0, centerOfMass.x);
			Assert::AreEqual(-999.0, centerOfMass.y);
		}
	};
}