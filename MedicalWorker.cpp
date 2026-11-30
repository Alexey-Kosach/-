#include "MedicalWorker.h"

int MedicalWorker::nextId = 1;

MedicalWorker::MedicalWorker() : id(nextId++), name("") {}

MedicalWorker::MedicalWorker(const std::string &name, const Specialization &specialization, const std::string &position, const int id)
    : id(id > 0 ? id : nextId++), name(name), specialization(specialization), position(position) 
{
    if (this->id >= nextId) nextId = this->id + 1;
}

int MedicalWorker::getId() const noexcept { return id; }
const std::string &MedicalWorker::getName() const noexcept { return name; }
const Specialization &MedicalWorker::getSpecialization() const noexcept { return specialization; }
const std::string &MedicalWorker::getPosition() const noexcept { return position; }
const std::vector<Observation> &MedicalWorker::getObservations() const noexcept { return observations; }
const std::vector<std::string> &MedicalWorker::getObservedPatients() const noexcept { return observedPatients; }

void MedicalWorker::addObservation(const Observation &observation) { observations.push_back(observation); }
void MedicalWorker::addObservedPatient(const std::string &patientName) { observedPatients.push_back(patientName); }

bool MedicalWorker::observesPatient(const std::string &patientName) const noexcept
{
    for (const std::string &p : observedPatients)
        if (p == patientName) return true;
    return false;
}

std::string MedicalWorker::getInfo() const
{
    return "ID: " + std::to_string(id) + "\n   ФИО: " + name + 
           "\n   Специализация: " + specialization.getTitle() + 
           "\n   Должность: " + position;
}
