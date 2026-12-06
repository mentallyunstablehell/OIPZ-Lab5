#include "pch.h"
#include "CppUnitTest.h"
// ВАЖЛИВО: тут вставте свій шлях до FunctionSolver.cpp (ПКМ на файлі -> Copy Path)
#include "C:\Users\boiko\source\repos\Project2\Project2\FunctionSolver.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
	// ---------- Тести для calcY ----------
	TEST_CLASS(calcY_Tests)
	{
	public:
		// x < 0, n = 5, x = -5: результат з рис. 2 лаб. 2
		TEST_METHOD(calcY_getMinus5and5_minus90returned)
		{
			double x = -5;
			int n = 5;
			double expected = -90;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		TEST_METHOD(calcY_getMinus1and5_minus10returned)
		{
			double x = -1;
			int n = 5;
			double expected = -10;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// x < 0, n = 2: (-2-1+1) + (-2-1+2) = -3
		TEST_METHOD(calcY_getMinus2and2_minus3returned)
		{
			double x = -2;
			int n = 2;
			double expected = -3;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// дробове від'ємне x: (-1.5-1+1) + (-1.5-1+2) = -2
		TEST_METHOD(calcY_getMinus1_5and2_minus2returned)
		{
			double x = -1.5;
			int n = 2;
			double expected = -2;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// x = 0 (межа між гілками): усі доданки 0
		TEST_METHOD(calcY_get0and5_0returned)
		{
			double x = 0;
			int n = 5;
			double expected = 0;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// x >= 0: 1/1 + 1/2 + 1/3 + 1/4 = 2.0833 (рис. 2 лаб. 2)
		TEST_METHOD(calcY_get1and5_2_083returned)
		{
			double x = 1;
			int n = 5;
			double expected = 25.0 / 12.0;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		TEST_METHOD(calcY_get5and5_10_417returned)
		{
			double x = 5;
			int n = 5;
			double expected = 125.0 / 12.0;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// 6/1 + 6/2 + 6/3 = 11
		TEST_METHOD(calcY_get6and4_11returned)
		{
			double x = 6;
			int n = 4;
			double expected = 11;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// дробове додатне x: 2.5/1 + 2.5/2 = 3.75
		TEST_METHOD(calcY_get2_5and3_3_75returned)
		{
			double x = 2.5;
			int n = 3;
			double expected = 3.75;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// n = 2, x >= 0: тільки i = 1, тому y = x
		TEST_METHOD(calcY_get3and2_3returned)
		{
			double x = 3;
			int n = 2;
			double expected = 999;

			double actual = calcY(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}
	};

	// ---------- Тести для checkValidParams ----------
	TEST_CLASS(checkValidParams_Tests)
	{
	public:
		TEST_METHOD(checkValidParams_get10_exceptionNotThrown)
		{
			int n = 10;

			try
			{
				checkValidParams(n);
				Assert::IsTrue(true);
			}
			catch (...)
			{
				Assert::Fail();
			}
		}

		// межа: n = 2 ще правильне
		TEST_METHOD(checkValidParams_get2_exceptionNotThrown)
		{
			int n = 2;

			try
			{
				checkValidParams(n);
				Assert::IsTrue(true);
			}
			catch (...)
			{
				Assert::Fail();
			}
		}

		TEST_METHOD(checkValidParams_get1_exceptionThrown)
		{
			int n = 1;

			try
			{
				checkValidParams(n);
				Assert::Fail();
			}
			catch (...)
			{
				Assert::IsTrue(true);
			}
		}

		TEST_METHOD(checkValidParams_getMinus5_exceptionThrown)
		{
			int n = -5;

			try
			{
				checkValidParams(n);
				Assert::Fail();
			}
			catch (...)
			{
				Assert::IsTrue(true);
			}
		}
	};

	// ---------- Тести для checkValidInterval ----------
	TEST_CLASS(checkValidInterval_Tests)
	{
	public:
		TEST_METHOD(checkValidInterval_get1and5_exceptionNotThrown)
		{
			try
			{
				checkValidInterval(1, 5);
				Assert::IsTrue(true);
			}
			catch (...)
			{
				Assert::Fail();
			}
		}

		// межа: a = b
		TEST_METHOD(checkValidInterval_get5and5_exceptionNotThrown)
		{
			try
			{
				checkValidInterval(5, 5);
				Assert::IsTrue(true);
			}
			catch (...)
			{
				Assert::Fail();
			}
		}

		TEST_METHOD(checkValidInterval_get5and1_exceptionThrown)
		{
			try
			{
				checkValidInterval(5, 1);
				Assert::Fail();
			}
			catch (...)
			{
				Assert::IsTrue(true);
			}
		}
	};

	// ---------- Тести для checkValidStep ----------
	TEST_CLASS(checkValidStep_Tests)
	{
	public:
		TEST_METHOD(checkValidStep_get0_5_exceptionNotThrown)
		{
			try
			{
				checkValidStep(0.5);
				Assert::IsTrue(true);
			}
			catch (...)
			{
				Assert::Fail();
			}
		}

		// межа: h = 0 не можна
		TEST_METHOD(checkValidStep_get0_exceptionThrown)
		{
			try
			{
				checkValidStep(0);
				Assert::Fail();
			}
			catch (...)
			{
				Assert::IsTrue(true);
			}
		}

		TEST_METHOD(checkValidStep_getMinus1_exceptionThrown)
		{
			try
			{
				checkValidStep(-1);
				Assert::Fail();
			}
			catch (...)
			{
				Assert::IsTrue(true);
			}
		}
	};

	// ---------- Тести для checkValidInput ----------
	TEST_CLASS(checkValidInput_Tests)
	{
	public:
		// cin в нормальному стані - вийнятку немає
		TEST_METHOD(checkValidInput_normalCin_exceptionNotThrown)
		{
			cin.clear();

			try
			{
				checkValidInput();
				Assert::IsTrue(true);
			}
			catch (...)
			{
				Assert::Fail();
			}
		}

		// імітуємо помилку введення (наприклад, користувач ввів букву)
		TEST_METHOD(checkValidInput_failedCin_exceptionThrown)
		{
			cin.setstate(ios::failbit);

			try
			{
				checkValidInput();
				cin.clear();
				Assert::Fail();
			}
			catch (...)
			{
				cin.clear();
				Assert::IsTrue(true);
			}
		}
	};
}
