#include "pch.h"
#include "CppUnitTest.h"
#include "../CollectionApplication.cpp" 

#include <stdio.h>
#include <string.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab11CUnitTest
{
	
	void WriteTestFile(char* fname, const char* content)
	{
		FILE* f = fopen(fname, "wb");
		if (f == NULL)
			return;
		fputs(content, f);
		fclose(f);
	}

	TEST_CLASS(Lab11CUnitTest)
	{
	public:

		TEST_METHOD(TestFourDotsOnePerLine)
		{
			char fname[] = "ut_c_four_dots.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, ".\n.\n.\n.\n");

			Assert::AreEqual(1, FindFourthDotFromEnd(fname, &i, &j));
			Assert::AreEqual(1, i);                             
			Assert::AreEqual(1, j);

			remove(fname);
		}

		TEST_METHOD(TestFiveDotsDifferentLines)
		{
			char fname[] = "ut_c_five_dots.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "Hello. World\nab.c.d\n\nend. x.\n");

			Assert::AreEqual(1, FindFourthDotFromEnd(fname, &i, &j));
			Assert::AreEqual(2, i);                             
			Assert::AreEqual(3, j);

			remove(fname);
		}

		TEST_METHOD(TestAllDotsInOneLine)
		{
			char fname[] = "ut_c_one_line.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "a.b.c.d.e.f\n");             

			Assert::AreEqual(1, FindFourthDotFromEnd(fname, &i, &j));
			Assert::AreEqual(1, i);
			Assert::AreEqual(4, j);                             

			remove(fname);
		}

		TEST_METHOD(TestEmptyLinesBetweenDots)
		{
			char fname[] = "ut_c_empty_lines.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "\n\n.\n\n.\n.\n\n.\n");       

			Assert::AreEqual(1, FindFourthDotFromEnd(fname, &i, &j));
			Assert::AreEqual(3, i);                             
			Assert::AreEqual(1, j);

			remove(fname);
		}

		TEST_METHOD(TestNoLineBreakAtEnd)
		{
			char fname[] = "ut_c_no_eol.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "a.\nb.\nc.\nd.");             

			Assert::AreEqual(1, FindFourthDotFromEnd(fname, &i, &j));
			Assert::AreEqual(1, i);
			Assert::AreEqual(2, j);

			remove(fname);
		}

		TEST_METHOD(TestWindowsLineEndings)
		{
			char fname[] = "ut_c_crlf.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "x.y.z.w.\r\nq\r\n");        

			Assert::AreEqual(1, FindFourthDotFromEnd(fname, &i, &j));
			Assert::AreEqual(1, i);
			Assert::AreEqual(2, j);

			remove(fname);
		}

		TEST_METHOD(TestVeryLongLine)
		{
			char fname[] = "ut_c_long_line.txt";
			char big[3100];
			int i = 0, j = 0;
			memset(big, 'a', 3000);                             
			strcpy(big + 3000, ".\n..\n.\n");                   
			WriteTestFile(fname, big);

			Assert::AreEqual(1, FindFourthDotFromEnd(fname, &i, &j));
			Assert::AreEqual(1, i);
			Assert::AreEqual(3001, j);

			remove(fname);
		}

		TEST_METHOD(TestFewerThanFourDots)
		{
			char fname[] = "ut_c_three_dots.txt";
			int i = 0, j = 0;
			WriteTestFile(fname, "a.b.c\n");                    

			Assert::AreEqual(0, FindFourthDotFromEnd(fname, &i, &j));

			remove(fname);
		}

		TEST_METHOD(TestFileDoesNotExist)
		{
			char fname[] = "ut_c_no_such_file.txt";
			int i = 0, j = 0;
			remove(fname);                                     

			Assert::AreEqual(0, FindFourthDotFromEnd(fname, &i, &j));
		}

		TEST_METHOD(TestResultNotChangedIfNotFound)
		{
			char fname[] = "ut_c_unchanged.txt";
			int i = -1, j = -1;
			WriteTestFile(fname, "a.b.c\n");

			Assert::AreEqual(0, FindFourthDotFromEnd(fname, &i, &j));
			Assert::AreEqual(-1, i);                           
			Assert::AreEqual(-1, j);

			remove(fname);
		}
	};
}
