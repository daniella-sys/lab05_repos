#include "pch.h"
#include "CppUnitTest.h"
#include "../CollectionApplication.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab11CppUnitTest
{
	void WriteTestFile(char* fname, const std::string& content)
	{
		std::ofstream fout(fname, std::ios::binary);
		fout << content;
	}

	TEST_CLASS(Lab11CppUnitTest)
	{
	public:

		TEST_METHOD(TestFourDotsOnePerLine)
		{
			char fname[] = "ut_cpp_four_dots.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, ".\n.\n.\n.\n");

			Assert::IsTrue(FindFourthDotFromEnd(fname, i, j));
			Assert::AreEqual(1, i);                             
			Assert::AreEqual(1, j);

			remove(fname);
		}

		TEST_METHOD(TestFiveDotsDifferentLines)
		{
			char fname[] = "ut_cpp_five_dots.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "Hello. World\nab.c.d\n\nend. x.\n");

			Assert::IsTrue(FindFourthDotFromEnd(fname, i, j));
			Assert::AreEqual(2, i);                             
			Assert::AreEqual(3, j);

			remove(fname);
		}

		TEST_METHOD(TestAllDotsInOneLine)
		{
			char fname[] = "ut_cpp_one_line.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "a.b.c.d.e.f\n");             

			Assert::IsTrue(FindFourthDotFromEnd(fname, i, j));
			Assert::AreEqual(1, i);
			Assert::AreEqual(4, j);                             

			remove(fname);
		}

		TEST_METHOD(TestEmptyLinesBetweenDots)
		{
			char fname[] = "ut_cpp_empty_lines.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "\n\n.\n\n.\n.\n\n.\n");       

			Assert::IsTrue(FindFourthDotFromEnd(fname, i, j));
			Assert::AreEqual(3, i);                             
			Assert::AreEqual(1, j);

			remove(fname);
		}

		TEST_METHOD(TestNoLineBreakAtEnd)
		{
			char fname[] = "ut_cpp_no_eol.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "a.\nb.\nc.\nd.");            

			Assert::IsTrue(FindFourthDotFromEnd(fname, i, j));
			Assert::AreEqual(1, i);
			Assert::AreEqual(2, j);

			remove(fname);
		}

		TEST_METHOD(TestWindowsLineEndings)
		{
			char fname[] = "ut_cpp_crlf.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "x.y.z.w.\r\nq\r\n");         

			Assert::IsTrue(FindFourthDotFromEnd(fname, i, j));
			Assert::AreEqual(1, i);
			Assert::AreEqual(2, j);

			remove(fname);
		}

		TEST_METHOD(TestVeryLongLine)
		{
			char fname[] = "ut_cpp_long_line.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, std::string(3000, 'a') + ".\n..\n.\n");   // 4 dots: (1,3001), (2,1), (2,2), (3,1)

			Assert::IsTrue(FindFourthDotFromEnd(fname, i, j));
			Assert::AreEqual(1, i);
			Assert::AreEqual(3001, j);

			remove(fname);
		}

		TEST_METHOD(TestFewerThanFourDots)
		{
			char fname[] = "ut_cpp_three_dots.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "a.b.c\n");                    

			Assert::IsFalse(FindFourthDotFromEnd(fname, i, j));

			remove(fname);
		}

		TEST_METHOD(TestFileDoesNotExist)
		{
			char fname[] = "ut_cpp_no_such_file.txt";
			int i = 0, j = 0;
			remove(fname);                                      

			Assert::IsFalse(FindFourthDotFromEnd(fname, i, j));
		}

		TEST_METHOD(TestResultNotChangedIfNotFound)
		{
			char fname[] = "ut_cpp_unchanged.txt";
			int i = -1, j = -1;
			WriteTestFile(fname, "a.b.c\n");

			Assert::IsFalse(FindFourthDotFromEnd(fname, i, j));
			Assert::AreEqual(-1, i);                            // output parameters are not touched
			Assert::AreEqual(-1, j);

			remove(fname);
		}
	};
}
