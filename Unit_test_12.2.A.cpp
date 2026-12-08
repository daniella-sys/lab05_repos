#include "pch.h"
#include "CppUnitTest.h"
#include "../CollectionApplication.cpp"

#include <stdio.h>
#include <string.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab12CUnitTest
{

	// створити студента з заданими оцінками 
	Student MakeStudent(int physics, int math, int informatics)
	{
		Student s;
		memset(&s, 0, sizeof(s));
		s.surname[0] = 'A';
		s.course = 1;
		s.speciality = COMPUTER_SCIENCE;
		s.physics = physics;
		s.math = math;
		s.informatics = informatics;
		return s;
	}

	// записати n студентів у бінарний файл
	void WriteStudents(char* fname, const Student* a, int n)
	{
		FILE* f = fopen(fname, "wb");
		if (f == NULL)
			return;
		if (n > 0)
			fwrite(a, sizeof(Student), n, f);
		fclose(f);
	}

	TEST_CLASS(Lab12CUnitTest)
	{
	public:

		// ---------- FindMinAverageBIN ----------

		TEST_METHOD(TestMinAverageSeveralStudents)
		{
			char fname[] = "ut12_2_min_several.bin";
			Student a[] = { MakeStudent(5, 4, 5), MakeStudent(4, 4, 3), MakeStudent(3, 5, 4) };
			double minAvg = 0;
			WriteStudents(fname, a, 3);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(11.0 / 3.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageSingleStudent)
		{
			char fname[] = "ut12_2_min_single.bin";
			Student a[] = { MakeStudent(5, 4, 3) };
			double minAvg = 0;
			WriteStudents(fname, a, 1);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(4.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageMinIsFirst)
		{
			char fname[] = "ut12_2_min_first.bin";
			Student a[] = { MakeStudent(2, 3, 3), MakeStudent(5, 5, 5), MakeStudent(4, 4, 4) };
			double minAvg = 0;
			WriteStudents(fname, a, 3);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(8.0 / 3.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageMinIsLast)
		{
			char fname[] = "ut12_2_min_last.bin";
			Student a[] = { MakeStudent(5, 5, 5), MakeStudent(4, 4, 5), MakeStudent(3, 3, 3) };
			double minAvg = 0;
			WriteStudents(fname, a, 3);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(3.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageEqualAverages)
		{
			char fname[] = "ut12_2_min_equal.bin";
			Student a[] = { MakeStudent(5, 3, 4), MakeStudent(4, 4, 4) };
			double minAvg = 0;
			WriteStudents(fname, a, 2);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(4.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageEmptyFile)
		{
			char fname[] = "ut12_2_min_empty.bin";
			double minAvg = -1;
			WriteStudents(fname, NULL, 0);

			Assert::IsFalse(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(-1.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageFileDoesNotExist)
		{
			char fname[] = "ut12_2_min_no_such_file.bin";
			double minAvg = -1;
			remove(fname);

			Assert::IsFalse(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(-1.0, minAvg, 1e-9);
		}

		// ---------- CountGoodBIN ----------

		TEST_METHOD(TestCountGoodSeveralStudents)
		{
			char fname[] = "ut12_2_good_several.bin";
			Student a[] = { MakeStudent(5, 4, 5), MakeStudent(4, 4, 3), MakeStudent(3, 5, 4) };
			int physics = -1, math = -1, informatics = -1;
			WriteStudents(fname, a, 3);

			Assert::IsTrue(CountGoodBIN(fname, physics, math, informatics));
			Assert::AreEqual(1, physics);
			Assert::AreEqual(2, math);
			Assert::AreEqual(1, informatics);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodNoFours)
		{
			char fname[] = "ut12_2_good_none.bin";
			Student a[] = { MakeStudent(5, 3, 2), MakeStudent(3, 5, 5) };
			int physics = -1, math = -1, informatics = -1;
			WriteStudents(fname, a, 2);

			Assert::IsTrue(CountGoodBIN(fname, physics, math, informatics));
			Assert::AreEqual(0, physics);
			Assert::AreEqual(0, math);
			Assert::AreEqual(0, informatics);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodAllFours)
		{
			char fname[] = "ut12_2_good_all.bin";
			Student a[] = { MakeStudent(4, 4, 4), MakeStudent(4, 4, 4), MakeStudent(4, 4, 4) };
			int physics = -1, math = -1, informatics = -1;
			WriteStudents(fname, a, 3);

			Assert::IsTrue(CountGoodBIN(fname, physics, math, informatics));
			Assert::AreEqual(3, physics);
			Assert::AreEqual(3, math);
			Assert::AreEqual(3, informatics);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodOnlyOneSubject)
		{
			char fname[] = "ut12_2_good_one.bin";
			Student a[] = { MakeStudent(4, 5, 3), MakeStudent(4, 3, 5), MakeStudent(4, 2, 2) };
			int physics = -1, math = -1, informatics = -1;
			WriteStudents(fname, a, 3);

			Assert::IsTrue(CountGoodBIN(fname, physics, math, informatics));
			Assert::AreEqual(3, physics);
			Assert::AreEqual(0, math);
			Assert::AreEqual(0, informatics);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodEmptyFile)
		{
			char fname[] = "ut12_2_good_empty.bin";
			int physics = 99, math = 99, informatics = 99;
			WriteStudents(fname, NULL, 0);

			Assert::IsTrue(CountGoodBIN(fname, physics, math, informatics));
			Assert::AreEqual(0, physics);
			Assert::AreEqual(0, math);
			Assert::AreEqual(0, informatics);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodFileDoesNotExist)
		{
			char fname[] = "ut12_2_good_no_such_file.bin";
			int physics = 99, math = 99, informatics = 99;
			remove(fname);

			Assert::IsFalse(CountGoodBIN(fname, physics, math, informatics));
		}
	};
}
