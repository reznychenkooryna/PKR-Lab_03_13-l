#include "pch.h"
#include "CppUnitTest.h"
#include "../ПКР РІ-13 Резниченко ЛР-3.13 л/ПКР РІ-13 Резниченко ЛР-3.13 л.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
            // Arrange
            vector<Price> table(TABLE_SIZE);
            string pName = "Juice";
            string sName = "Market";
            double costValue = 45.0;

            // Act
            insertToHash(table, pName, sName, costValue);
            int index = findInHash(table, pName);

            // Assert
            Assert::AreNotEqual(-1, index);
            Assert::AreEqual(sName, table[index].shopName);
            Assert::AreEqual(costValue, table[index].cost);
		}
	};
}
