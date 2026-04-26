#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../lab12.5/lab12.5.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestPush)
		{
			Elem* top = NULL;

			push(top, 10);
			push(top, 20);

			Assert::IsNotNull(top);
			Assert::AreEqual(20, top->info);
			Assert::IsNotNull(top->link);
			Assert::AreEqual(10, top->link->info);
			Assert::IsNull(top->link->link);

			deleteStack(top);
		}

		TEST_METHOD(TestBuildStackFromFile)
		{
			const char* testFilename = "TestFile.txt";
			std::ofstream outFile(testFilename);
			outFile << "5 -3 15 0 8";
			outFile.close();

			Elem* top = NULL;

			bool result = buildStackFromFile(top, testFilename);

			Assert::IsTrue(result);
			Assert::IsNotNull(top);

			Assert::AreEqual(8, top->info);
			Assert::AreEqual(15, top->link->info);
			Assert::AreEqual(5, top->link->link->info);
			Assert::IsNull(top->link->link->link);

			deleteStack(top);
			std::remove(testFilename);
		}

		TEST_METHOD(TestFileNotFound)
		{
			Elem* top = NULL;

			bool result = buildStackFromFile(top, "NonExistentFile.txt");

			Assert::IsFalse(result);
			Assert::IsNull(top);
		}
	};
}