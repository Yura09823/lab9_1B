#include "pch.h"
#include "CppUnitTest.h"
#include "../lab9_1B/lab9_1B.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace StudentTests
{
    TEST_CLASS(StudentTests)
    {
    public:
        TEST_METHOD(TestCountGoodStudents)
        {
            Student students[3];

            students[0].prizv = "Іваненко";
            students[0].kurs = 1;
            students[0].spec = KN;
            students[0].mark_fiz = 5;
            students[0].mark_mat = 4;
            students[0].mark_prog = 5; 

            students[1].prizv = "Петренко";
            students[1].kurs = 2;
            students[1].spec = INF;
            students[1].mark_fiz = 3;
            students[1].mark_mat = 4;
            students[1].mark_chis_met = 4; 

            students[2].prizv = "Сидоренко";
            students[2].kurs = 3;
            students[2].spec = ME;
            students[2].mark_fiz = 4;
            students[2].mark_mat = 4;
            students[2].mark_ped = 4; 

            int N = 3;

            int actualCount = CountGoodStudents(students, N);

            int expectedCount = 2;
            Assert::AreEqual(expectedCount, actualCount);
        }

        TEST_METHOD(TestPercentLowAvg)
        {
            Student students[4];

            students[0].spec = KN;
            students[0].mark_fiz = 5;
            students[0].mark_mat = 5;
            students[0].mark_prog = 5;

            students[1].spec = INF;
            students[1].mark_fiz = 3;
            students[1].mark_mat = 3;
            students[1].mark_chis_met = 3;

            students[2].spec = ME;
            students[2].mark_fiz = 3;
            students[2].mark_mat = 4;
            students[2].mark_ped = 4;

            students[3].spec = FI;
            students[3].mark_fiz = 4;
            students[3].mark_mat = 4;
            students[3].mark_ped = 4;

            int N = 4;

            double actualPercent = PercentLowAvg(students, N);

            double expectedPercent = 50.0;

            Assert::AreEqual(expectedPercent, actualPercent, 0.001);
        }
    };
}