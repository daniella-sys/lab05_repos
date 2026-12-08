#include "pch.h"
#include "CppUnitTest.h"
#include "../CollectionApplication.cpp"

#include <stdio.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab12CUnitTest
{

	// записати n чисел у бінарний файл
	void WriteDoubles(char* fname, const double* a, int n)
	{
		FILE* f = fopen(fname, "wb");
		if (f == NULL)
			return;
		if (n > 0)
			fwrite(a, sizeof(double), n, f);
		fclose(f);
	}

	// прочитати числа з бінарного файлу, повертає кількість прочитаних
	int ReadDoubles(char* fname, double* a, int maxN)
	{
		FILE* f = fopen(fname, "rb");
		if (f == NULL)
			return 0;
		int n = (int)fread(a, sizeof(double), maxN, f);
		fclose(f);
		return n;
	}

	TEST_CLASS(Lab12CUnitTest)
	{
	public:

		TEST_METHOD(TestMixedNumbers)
		{
			char fname[] = "ut12_mixed_in.bin";
			char gname[] = "ut12_mixed_out.bin";
			double in[] = { 3, -2, 5, -4, -1.5 };
			double out[10];
			WriteDoubles(fname, in, 5);

			WriteSumsOfNegativesBIN(fname, gname);

			Assert::AreEqual(3, ReadDoubles(gname, out, 10));
			Assert::AreEqual(-2.0, out[0], 1e-9);
			Assert::AreEqual(-6.0, out[1], 1e-9);
			Assert::AreEqual(-7.5, out[2], 1e-9);

			remove(fname);
			remove(gname);
		}

		TEST_METHOD(TestAllNegative)
		{
			char fname[] = "ut12_all_neg_in.bin";
			char gname[] = "ut12_all_neg_out.bin";
			double in[] = { -1, -2, -3, -4 };
			double out[10];
			WriteDoubles(fname, in, 4);

			WriteSumsOfNegativesBIN(fname, gname);

			Assert::AreEqual(4, ReadDoubles(gname, out, 10));
			Assert::AreEqual(-1.0, out[0], 1e-9);
			Assert::AreEqual(-3.0, out[1], 1e-9);
			Assert::AreEqual(-6.0, out[2], 1e-9);
			Assert::AreEqual(-10.0, out[3], 1e-9);

			remove(fname);
			remove(gname);
		}

		TEST_METHOD(TestNoNegativeNumbers)
		{
			char fname[] = "ut12_no_neg_in.bin";
			char gname[] = "ut12_no_neg_out.bin";
			double in[] = { 1, 2.5, 100, 7 };
			double out[10];
			WriteDoubles(fname, in, 4);

			WriteSumsOfNegativesBIN(fname, gname);

			Assert::AreEqual(0, ReadDoubles(gname, out, 10));

			remove(fname);
			remove(gname);
		}

		TEST_METHOD(TestZeroIsNotNegative)
		{
			char fname[] = "ut12_zero_in.bin";
			char gname[] = "ut12_zero_out.bin";
			double in[] = { 0, -5, 0, -3, 0 };
			double out[10];
			WriteDoubles(fname, in, 5);

			WriteSumsOfNegativesBIN(fname, gname);

			Assert::AreEqual(2, ReadDoubles(gname, out, 10));
			Assert::AreEqual(-5.0, out[0], 1e-9);
			Assert::AreEqual(-8.0, out[1], 1e-9);

			remove(fname);
			remove(gname);
		}

		TEST_METHOD(TestSingleNegativeNumber)
		{
			char fname[] = "ut12_single_in.bin";
			char gname[] = "ut12_single_out.bin";
			double in[] = { 10, -42.25, 7 };
			double out[10];
			WriteDoubles(fname, in, 3);

			WriteSumsOfNegativesBIN(fname, gname);

			Assert::AreEqual(1, ReadDoubles(gname, out, 10));
			Assert::AreEqual(-42.25, out[0], 1e-9);

			remove(fname);
			remove(gname);
		}

		TEST_METHOD(TestEmptyInputFile)
		{
			char fname[] = "ut12_empty_in.bin";
			char gname[] = "ut12_empty_out.bin";
			double out[10];
			WriteDoubles(fname, NULL, 0);

			WriteSumsOfNegativesBIN(fname, gname);

			Assert::AreEqual(0, ReadDoubles(gname, out, 10));

			remove(fname);
			remove(gname);
		}

		TEST_METHOD(TestInputFileDoesNotExist)
		{
			char fname[] = "ut12_no_such_file.bin";
			char gname[] = "ut12_no_such_out.bin";
			double out[10];
			remove(fname);

			WriteSumsOfNegativesBIN(fname, gname);

			Assert::AreEqual(0, ReadDoubles(gname, out, 10));

			remove(gname);
		}
	};
}
