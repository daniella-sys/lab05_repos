#include "pch.h"
#include "CppUnitTest.h"
#include "../CollectionApplication.cpp"

#include <stdio.h>
#include <string.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab12CUnitTest
{

	// створити студента з заданою спеціальністю та оцінками;
	// third - третя оцінка (програмування / чисельні методи / педагогіка - залежно від спеціальності)
	Student MakeStudent(Speciality speciality, int physics, int math, int third)
	{
		Student s;
		memset(&s, 0, sizeof(s));
		s.surname[0] = 'A';
		s.course = 1;
		s.speciality = speciality;
		s.physics = physics;
		s.math = math;
		switch (speciality)
		{
		case COMPUTER_SCIENCE:
			s.third.programming = third;
			break;
		case INFORMATICS:
			s.third.numericalMethods = third;
			break;
		default:
			s.third.pedagogy = third;
		}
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

		// ---------- ThirdMarkOf, StudentAverage ----------

		TEST_METHOD(TestThirdMarkOfEachSpeciality)
		{
			Student cs = MakeStudent(COMPUTER_SCIENCE, 5, 5, 3);
			Student inf = MakeStudent(INFORMATICS, 5, 5, 4);
			Student labor = MakeStudent(LABOR_TRAINING, 5, 5, 5);

			Assert::AreEqual(3, ThirdMarkOf(cs));
			Assert::AreEqual(4, ThirdMarkOf(inf));
			Assert::AreEqual(5, ThirdMarkOf(labor));
		}

		TEST_METHOD(TestStudentAverageUsesThirdMark)
		{
			Student s = MakeStudent(MATH_ECONOMICS, 5, 4, 3);

			Assert::AreEqual(4.0, StudentAverage(s), 1e-9);
		}

		// ---------- FindMinAverageBIN ----------

		TEST_METHOD(TestMinAverageSeveralStudents)
		{
			char fname[] = "ut12_2b_min_several.bin";
			Student a[] = { MakeStudent(COMPUTER_SCIENCE, 5, 4, 5),
							MakeStudent(INFORMATICS, 4, 4, 3),
							MakeStudent(PHYSICS_INFORMATICS, 3, 5, 4) };
			double minAvg = 0;
			WriteStudents(fname, a, 3);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(11.0 / 3.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageSingleStudent)
		{
			char fname[] = "ut12_2b_min_single.bin";
			Student a[] = { MakeStudent(LABOR_TRAINING, 5, 4, 3) };
			double minAvg = 0;
			WriteStudents(fname, a, 1);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(4.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageMinIsFirst)
		{
			char fname[] = "ut12_2b_min_first.bin";
			Student a[] = { MakeStudent(COMPUTER_SCIENCE, 2, 3, 3),
							MakeStudent(INFORMATICS, 5, 5, 5),
							MakeStudent(MATH_ECONOMICS, 4, 4, 4) };
			double minAvg = 0;
			WriteStudents(fname, a, 3);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(8.0 / 3.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageMinIsLast)
		{
			char fname[] = "ut12_2b_min_last.bin";
			Student a[] = { MakeStudent(COMPUTER_SCIENCE, 5, 5, 5),
							MakeStudent(INFORMATICS, 4, 4, 5),
							MakeStudent(LABOR_TRAINING, 3, 3, 3) };
			double minAvg = 0;
			WriteStudents(fname, a, 3);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(3.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageEqualAverages)
		{
			char fname[] = "ut12_2b_min_equal.bin";
			Student a[] = { MakeStudent(COMPUTER_SCIENCE, 5, 3, 4),
							MakeStudent(PHYSICS_INFORMATICS, 4, 4, 4) };
			double minAvg = 0;
			WriteStudents(fname, a, 2);

			Assert::IsTrue(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(4.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageEmptyFile)
		{
			char fname[] = "ut12_2b_min_empty.bin";
			double minAvg = -1;
			WriteStudents(fname, NULL, 0);

			Assert::IsFalse(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(-1.0, minAvg, 1e-9);

			remove(fname);
		}

		TEST_METHOD(TestMinAverageFileDoesNotExist)
		{
			char fname[] = "ut12_2b_min_no_such_file.bin";
			double minAvg = -1;
			remove(fname);

			Assert::IsFalse(FindMinAverageBIN(fname, minAvg));
			Assert::AreEqual(-1.0, minAvg, 1e-9);
		}

		// ---------- CountGoodBIN ----------

		TEST_METHOD(TestCountGoodSeveralStudents)
		{
			char fname[] = "ut12_2b_good_several.bin";
			Student a[] = { MakeStudent(COMPUTER_SCIENCE, 5, 4, 4),
							MakeStudent(INFORMATICS, 4, 4, 4),
							MakeStudent(PHYSICS_INFORMATICS, 3, 5, 4),
							MakeStudent(MATH_ECONOMICS, 4, 3, 4) };
			GoodCounts c = { -1, -1, -1, -1, -1 };
			WriteStudents(fname, a, 4);

			Assert::IsTrue(CountGoodBIN(fname, c));
			Assert::AreEqual(2, c.physics);
			Assert::AreEqual(2, c.math);
			Assert::AreEqual(1, c.programming);
			Assert::AreEqual(1, c.numericalMethods);
			Assert::AreEqual(2, c.pedagogy);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodNoFours)
		{
			char fname[] = "ut12_2b_good_none.bin";
			Student a[] = { MakeStudent(COMPUTER_SCIENCE, 5, 3, 2),
							MakeStudent(INFORMATICS, 3, 5, 5),
							MakeStudent(LABOR_TRAINING, 5, 5, 3) };
			GoodCounts c = { -1, -1, -1, -1, -1 };
			WriteStudents(fname, a, 3);

			Assert::IsTrue(CountGoodBIN(fname, c));
			Assert::AreEqual(0, c.physics);
			Assert::AreEqual(0, c.math);
			Assert::AreEqual(0, c.programming);
			Assert::AreEqual(0, c.numericalMethods);
			Assert::AreEqual(0, c.pedagogy);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodAllFours)
		{
			char fname[] = "ut12_2b_good_all.bin";
			Student a[] = { MakeStudent(COMPUTER_SCIENCE, 4, 4, 4),
							MakeStudent(INFORMATICS, 4, 4, 4),
							MakeStudent(MATH_ECONOMICS, 4, 4, 4),
							MakeStudent(PHYSICS_INFORMATICS, 4, 4, 4),
							MakeStudent(LABOR_TRAINING, 4, 4, 4) };
			GoodCounts c = { -1, -1, -1, -1, -1 };
			WriteStudents(fname, a, 5);

			Assert::IsTrue(CountGoodBIN(fname, c));
			Assert::AreEqual(5, c.physics);
			Assert::AreEqual(5, c.math);
			Assert::AreEqual(1, c.programming);
			Assert::AreEqual(1, c.numericalMethods);
			Assert::AreEqual(3, c.pedagogy);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodOnlyThirdMarks)
		{
			char fname[] = "ut12_2b_good_third.bin";
			Student a[] = { MakeStudent(COMPUTER_SCIENCE, 5, 5, 4),
							MakeStudent(COMPUTER_SCIENCE, 5, 5, 4),
							MakeStudent(INFORMATICS, 5, 5, 4),
							MakeStudent(LABOR_TRAINING, 5, 5, 4) };
			GoodCounts c = { -1, -1, -1, -1, -1 };
			WriteStudents(fname, a, 4);

			Assert::IsTrue(CountGoodBIN(fname, c));
			Assert::AreEqual(0, c.physics);
			Assert::AreEqual(0, c.math);
			Assert::AreEqual(2, c.programming);
			Assert::AreEqual(1, c.numericalMethods);
			Assert::AreEqual(1, c.pedagogy);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodEmptyFile)
		{
			char fname[] = "ut12_2b_good_empty.bin";
			GoodCounts c = { 99, 99, 99, 99, 99 };
			WriteStudents(fname, NULL, 0);

			Assert::IsTrue(CountGoodBIN(fname, c));
			Assert::AreEqual(0, c.physics);
			Assert::AreEqual(0, c.math);
			Assert::AreEqual(0, c.programming);
			Assert::AreEqual(0, c.numericalMethods);
			Assert::AreEqual(0, c.pedagogy);

			remove(fname);
		}

		TEST_METHOD(TestCountGoodFileDoesNotExist)
		{
			char fname[] = "ut12_2b_good_no_such_file.bin";
			GoodCounts c = { 99, 99, 99, 99, 99 };
			remove(fname);

			Assert::IsFalse(CountGoodBIN(fname, c));
		}
	};
}
