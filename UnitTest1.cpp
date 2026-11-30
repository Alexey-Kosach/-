#include "pch.h"
#include "CppUnitTest.h"

#include "Hospital.h"
#include "Person.h"
#include "MedicalWorker.h"
#include "Patient.h"
#include "Ward.h"
#include "Specialization.h"
#include "Observation.h"

#include <string>
#include <sstream>
#include <iostream>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

/**
 * @brief Пространство имен для модульных тестов больницы.
 */
namespace HospitalTests
{
    /**
     * @brief Тесты для класса Ward.
     */
    TEST_CLASS(WardTests)
    {
    public:
        /**
         * @brief Проверка конструктора по умолчанию.
         */
        TEST_METHOD(DefaultConstructor)
        {
            Ward w;
            Assert::AreEqual(std::string(""), w.getNumber());
        }

        /**
         * @brief Проверка конструктора с параметрами и геттера.
         */
        TEST_METHOD(ParameterizedConstructor)
        {
            Ward w("101");
            Assert::AreEqual(std::string("101"), w.getNumber());
        }
    };

    /**
     * @brief Тесты для класса Specialization.
     */
    TEST_CLASS(SpecializationTests)
    {
    public:
        /**
         * @brief Проверка конструктора по умолчанию.
         */
        TEST_METHOD(DefaultConstructor)
        {
            Specialization s;
            Assert::AreEqual(std::string(""), s.getTitle());
        }

        /**
         * @brief Проверка конструктора с параметрами и геттера.
         */
        TEST_METHOD(ParameterizedConstructor)
        {
            Specialization s("Терапевт");
            Assert::AreEqual(std::string("Терапевт"), s.getTitle());
        }
    };

    /**
     * @brief Тесты для класса Observation.
     */
    TEST_CLASS(ObservationTests)
    {
    public:
        /**
         * @brief Проверка конструктора по умолчанию.
         */
        TEST_METHOD(DefaultConstructor)
        {
            Observation o;
            Assert::AreEqual(std::string(""), o.getPatientName());
            Assert::AreEqual(0, o.getDays());
        }

        /**
         * @brief Проверка геттеров и toString().
         */
        TEST_METHOD(GettersAndToString)
        {
            Observation o("Петров П.П.", "15.10.2023", 5);
            Assert::AreEqual(std::string("Петров П.П."), o.getPatientName());
            Assert::AreEqual(std::string("15.10.2023"), o.getDate());
            Assert::AreEqual(5, o.getDays());

            std::string s = o.toString();
            Assert::IsTrue(s.find("Петров П.П.") != std::string::npos);
        }
    };

    /**
     * @brief Тесты для класса Person.
     */
    TEST_CLASS(PersonTests)
    {
    public:
        /**
         * @brief Проверка конструктора по умолчанию и автогенерации ID.
         */
        TEST_METHOD(DefaultConstructorHasValidId)
        {
            Person p;
            Assert::IsTrue(p.getId() > 0);
            Assert::AreEqual(std::string(""), p.getName());
        }

        /**
         * @brief Проверка конструктора с явным ID.
         */
        TEST_METHOD(ConstructorWithExplicitId)
        {
            Person p("Петров П.П.", 42);
            Assert::AreEqual(42, p.getId());
            Assert::AreEqual(std::string("Петров П.П."), p.getName());
        }

        /**
         * @brief Проверка метода getInfo().
         */
        TEST_METHOD(GetInfo)
        {
            Person p("Сидоров С.С.", 10);
            std::string info = p.getInfo();
            Assert::IsTrue(info.find("ID: 10") != std::string::npos);
            Assert::IsTrue(info.find("Сидоров С.С.") != std::string::npos);
        }
    };

    /**
     * @brief Тесты для класса MedicalWorker.
     */
    TEST_CLASS(MedicalWorkerTests)
    {
    public:
        /**
         * @brief Проверка конструктора по умолчанию.
         */
        TEST_METHOD(DefaultConstructor)
        {
            MedicalWorker w;
            Assert::IsTrue(w.getId() > 0);
            Assert::AreEqual(std::string(""), w.getName());
            Assert::AreEqual(std::string(""), w.getSpecialization().getTitle());
            Assert::AreEqual(std::string(""), w.getPosition());
            Assert::IsTrue(w.getObservations().empty());
            Assert::IsTrue(w.getObservedPatients().empty());
        }

        /**
         * @brief Проверка конструктора с параметрами.
         */
        TEST_METHOD(ParameterizedConstructor)
        {
            MedicalWorker w("Иванов И.И.", Specialization("Терапевт"), "Врач-терапевт");
            Assert::IsTrue(w.getId() > 0);
            Assert::AreEqual(std::string("Иванов И.И."), w.getName());
            Assert::AreEqual(std::string("Терапевт"), w.getSpecialization().getTitle());
            Assert::AreEqual(std::string("Врач-терапевт"), w.getPosition());
        }

        /**
         * @brief Проверка конструктора с явным ID.
         */
        TEST_METHOD(ConstructorWithExplicitId)
        {
            MedicalWorker w("Смирнов О.В.", Specialization("Хирург"), "Врач-хирург", 99);
            Assert::AreEqual(99, w.getId());
            Assert::AreEqual(std::string("Смирнов О.В."), w.getName());
        }

        /**
         * @brief Проверка добавления и получения наблюдений.
         */
        TEST_METHOD(AddAndGetObservations)
        {
            MedicalWorker w("Иванов И.И.", Specialization("Терапевт"), "Врач");
            Assert::IsTrue(w.getObservations().empty());

            w.addObservation(Observation("Петров П.П.", "15.10.2023", 5));
            w.addObservation(Observation("Сидорова А.С.", "20.10.2023", 3));

            Assert::AreEqual(size_t(2), w.getObservations().size());
            Assert::AreEqual(std::string("Петров П.П."), w.getObservations()[0].getPatientName());
            Assert::AreEqual(std::string("20.10.2023"), w.getObservations()[1].getDate());
        }

        /**
         * @brief Проверка списка наблюдаемых пациентов и метода observesPatient.
         */
        TEST_METHOD(ObservedPatientsAndObservesPatient)
        {
            MedicalWorker w("Иванов И.И.", Specialization("Терапевт"), "Врач");

            Assert::IsTrue(w.getObservedPatients().empty());
            Assert::IsFalse(w.observesPatient("Петров П.П."));

            w.addObservedPatient("Петров П.П.");
            w.addObservedPatient("Сидорова А.С.");

            Assert::AreEqual(size_t(2), w.getObservedPatients().size());
            Assert::IsTrue(w.observesPatient("Петров П.П."));
            Assert::IsTrue(w.observesPatient("Сидорова А.С."));
            Assert::IsFalse(w.observesPatient("Кузнецов Д.А."));
        }

        /**
         * @brief Проверка строки getInfo().
         */
        TEST_METHOD(GetInfoContainsAllFields)
        {
            MedicalWorker w("Иванов И.И.", Specialization("Терапевт"), "Врач-терапевт", 77);
            std::string info = w.getInfo();

            Assert::IsTrue(info.find("ID: 77") != std::string::npos);
            Assert::IsTrue(info.find("Иванов И.И.") != std::string::npos);
            Assert::IsTrue(info.find("Терапевт") != std::string::npos);
            Assert::IsTrue(info.find("Врач-терапевт") != std::string::npos);
        }
    };

    /**
     * @brief Тесты для класса Patient.
     */
    TEST_CLASS(PatientTests)
    {
    public:
        /**
         * @brief Проверка конструктора по умолчанию.
         */
        TEST_METHOD(DefaultConstructor)
        {
            Patient p;
            Assert::IsTrue(p.getId() > 0);
            Assert::AreEqual(std::string(""), p.getName());
            Assert::AreEqual(std::string(""), p.getWard().getNumber());
            Assert::AreEqual(std::string(""), p.getDoctorName());
            Assert::IsTrue(p.getDiagnoses().empty());
        }

        /**
         * @brief Проверка конструктора с параметрами.
         */
        TEST_METHOD(ParameterizedConstructor)
        {
            Patient p("Петров П.П.", Ward("101"), "Иванов И.И.");
            Assert::IsTrue(p.getId() > 0);
            Assert::AreEqual(std::string("Петров П.П."), p.getName());
            Assert::AreEqual(std::string("101"), p.getWard().getNumber());
            Assert::AreEqual(std::string("Иванов И.И."), p.getDoctorName());
        }

        /**
         * @brief Проверка конструктора с явным ID.
         */
        TEST_METHOD(ConstructorWithExplicitId)
        {
            Patient p("Сидорова А.С.", Ward("102"), "Смирнов О.В.", 55);
            Assert::AreEqual(55, p.getId());
            Assert::AreEqual(std::string("102"), p.getWard().getNumber());
        }

        /**
         * @brief Проверка добавления и поиска диагнозов.
         */
        TEST_METHOD(DiagnosesAndHasDiagnosis)
        {
            Patient p("Петров П.П.", Ward("101"), "Иванов И.И.");

            Assert::IsTrue(p.getDiagnoses().empty());
            Assert::IsFalse(p.hasDiagnosis("Гастрит"));

            p.addDiagnosis("Гастрит");
            p.addDiagnosis("ОРВИ");

            Assert::AreEqual(size_t(2), p.getDiagnoses().size());
            Assert::IsTrue(p.hasDiagnosis("Гастрит"));
            Assert::IsTrue(p.hasDiagnosis("ОРВИ"));
            Assert::IsFalse(p.hasDiagnosis("Перелом"));
        }

        /**
         * @brief Проверка строки getInfo().
         */
        TEST_METHOD(GetInfoContainsAllFields)
        {
            Patient p("Петров П.П.", Ward("101"), "Иванов И.И.", 33);
            std::string info = p.getInfo();

            Assert::IsTrue(info.find("ID: 33") != std::string::npos);
            Assert::IsTrue(info.find("Петров П.П.") != std::string::npos);
            Assert::IsTrue(info.find("101") != std::string::npos);
            Assert::IsTrue(info.find("Иванов И.И.") != std::string::npos);
        }
    };

    /**
     * @brief Тесты для класса Hospital.
     */
    TEST_CLASS(HospitalTests)
    {
    public:
        /**
         * @brief Проверка пустых коллекций в конструкторе по умолчанию.
         */
        TEST_METHOD(DefaultConstructorEmptyCollections)
        {
            Hospital h;
            Assert::IsTrue(h.getPersons().empty());
            Assert::IsTrue(h.getWorkers().empty());
            Assert::IsTrue(h.getPatients().empty());
            Assert::IsTrue(h.getWards().empty());
            Assert::IsTrue(h.getSpecializations().empty());
        }

        /**
         * @brief Проверка добавления медработников и пациентов.
         */
        TEST_METHOD(AddAndGetWorkersAndPatients)
        {
            Hospital h;

            MedicalWorker w("Иванов И.И.", Specialization("Терапевт"), "Врач");
            h.addWorker(w);
            h.addWorker(w); // Дубликат не должен добавиться
            Assert::AreEqual(size_t(1), h.getWorkers().size());

            Patient p("Петров П.П.", Ward("101"), "Иванов И.И.");
            h.addPatient(p);
            h.addPatient(p);
            Assert::AreEqual(size_t(1), h.getPatients().size());
        }

        /**
         * @brief Проверка защиты от дублирования ID между разными коллекциями.
         */
        TEST_METHOD(DuplicateIdRejectedAcrossLists)
        {
            Hospital h;

            MedicalWorker w1("Иванов И.И.", Specialization("Терапевт"), "Врач", 100);
            MedicalWorker w2("Петров П.П.", Specialization("Хирург"), "Врач", 100);
            Patient pSameId("Сидоров С.С.", Ward("101"), "Иванов И.И.", 100);

            h.addWorker(w1);
            h.addWorker(w2);
            h.addPatient(pSameId);

            Assert::AreEqual(size_t(1), h.getWorkers().size());
            Assert::AreEqual(size_t(0), h.getPatients().size()); // Пациент не добавился, так как ID 100 занят
            Assert::AreEqual(std::string("Иванов И.И."), h.getWorkers()[0].getName());
        }

        /**
         * @brief Проверка дедупликации палат и специализаций.
         */
        TEST_METHOD(AddWardAndSpecializationDeduplication)
        {
            Hospital h;

            h.addWard(Ward("101"));
            h.addWard(Ward("101"));
            h.addWard(Ward("102"));
            Assert::AreEqual(size_t(2), h.getWards().size());
            Assert::AreEqual(std::string("101"), h.getWards()[0].getNumber());
            Assert::AreEqual(std::string("102"), h.getWards()[1].getNumber());

            h.addSpecialization(Specialization("Терапевт"));
            h.addSpecialization(Specialization("Терапевт"));
            h.addSpecialization(Specialization("Хирург"));
            Assert::AreEqual(size_t(2), h.getSpecializations().size());
            Assert::AreEqual(std::string("Терапевт"), h.getSpecializations()[0].getTitle());
            Assert::AreEqual(std::string("Хирург"), h.getSpecializations()[1].getTitle());
        }

        /**
         * @brief Проверка полиморфизма через ссылки базового типа.
         */
        TEST_METHOD(PolymorphismByReference)
        {
            Person p("Базовый человек", 999);
            MedicalWorker w("Иванов И.И.", Specialization("Терапевт"), "Врач");

            const Person& pRef = p;
            const Person& wRef = w;

            Assert::IsTrue(pRef.getInfo().find("Терапевт") == std::string::npos);
            Assert::IsTrue(wRef.getInfo().find("Терапевт") != std::string::npos);
        }

        /**
         * @brief Проверка вывода списка медработников.
         */
        TEST_METHOD(PrintWorkersOutput)
        {
            Hospital h;
            h.addWorker(MedicalWorker("Иванов И.И.", Specialization("Терапевт"), "Врач-терапевт", 1));

            std::streambuf* oldCout = std::cout.rdbuf();
            std::ostringstream captured;
            std::cout.rdbuf(captured.rdbuf());

            h.printWorkers();

            std::cout.rdbuf(oldCout);
            std::string output = captured.str();

            Assert::IsTrue(output.find("Иванов И.И.") != std::string::npos);
            Assert::IsTrue(output.find("Терапевт") != std::string::npos);
        }

        /**
         * @brief Проверка вывода списка пациентов.
         */
        TEST_METHOD(PrintPatientsOutput)
        {
            Hospital h;
            h.addPatient(Patient("Петров П.П.", Ward("101"), "Иванов И.И.", 2));

            std::streambuf* oldCout = std::cout.rdbuf();
            std::ostringstream captured;
            std::cout.rdbuf(captured.rdbuf());

            h.printPatients();

            std::cout.rdbuf(oldCout);
            std::string output = captured.str();

            Assert::IsTrue(output.find("Петров П.П.") != std::string::npos);
            Assert::IsTrue(output.find("101") != std::string::npos);
        }

        /**
         * @brief Проверка вывода медработников, наблюдающих за пациентом.
         */
        TEST_METHOD(PrintWorkersForPatientOutput)
        {
            Hospital h;

            MedicalWorker w1("Иванов И.И.", Specialization("Терапевт"), "Врач");
            w1.addObservedPatient("Петров П.П.");

            MedicalWorker w2("Смирнов О.В.", Specialization("Хирург"), "Врач");
            w2.addObservedPatient("Сидорова А.С.");

            h.addWorker(w1);
            h.addWorker(w2);

            std::streambuf* oldCout = std::cout.rdbuf();
            std::ostringstream captured;
            std::cout.rdbuf(captured.rdbuf());

            h.printWorkersForPatient("Петров П.П.");

            std::cout.rdbuf(oldCout);
            std::string output = captured.str();

            Assert::IsTrue(output.find("Иванов И.И.") != std::string::npos);
            Assert::IsTrue(output.find("Смирнов О.В.") == std::string::npos);
        }

        /**
         * @brief Проверка вывода пациентов у медработника.
         */
        TEST_METHOD(PrintPatientsForWorkerOutput)
        {
            Hospital h;

            h.addPatient(Patient("Петров П.П.", Ward("101"), "Иванов И.И."));
            h.addPatient(Patient("Сидорова А.С.", Ward("102"), "Смирнов О.В."));

            std::streambuf* oldCout = std::cout.rdbuf();
            std::ostringstream captured;
            std::cout.rdbuf(captured.rdbuf());

            h.printPatientsForWorker("Иванов И.И.");

            std::cout.rdbuf(oldCout);
            std::string output = captured.str();

            Assert::IsTrue(output.find("Петров П.П.") != std::string::npos);
            Assert::IsTrue(output.find("Сидорова А.С.") == std::string::npos);
        }

        /**
         * @brief Проверка вывода пациентов по палате.
         */
        TEST_METHOD(PrintPatientsByWardOutput)
        {
            Hospital h;

            h.addPatient(Patient("Петров П.П.", Ward("101"), "Иванов И.И."));
            h.addPatient(Patient("Сидорова А.С.", Ward("101"), "Иванов И.И."));
            h.addPatient(Patient("Кузнецов Д.А.", Ward("102"), "Смирнов О.В."));

            std::streambuf* oldCout = std::cout.rdbuf();
            std::ostringstream captured;
            std::cout.rdbuf(captured.rdbuf());

            h.printPatientsByWard("101");

            std::cout.rdbuf(oldCout);
            std::string output = captured.str();

            Assert::IsTrue(output.find("Петров П.П.") != std::string::npos);
            Assert::IsTrue(output.find("Сидорова А.С.") != std::string::npos);
            Assert::IsTrue(output.find("Кузнецов Д.А.") == std::string::npos);
        }
    };
}
