//Small Clinic Management System for a local family clinic

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ================= Appointment Class ==================
class Appointment {
private:
    string date;
    string time;
    string reason;
    string status;       // "Scheduled", "Completed", "Canceled"
    string patientName;
    string doctorName;

public:
    Appointment(string _date, string _time, string _reason, string _patientName, string _doctorName){
        this->date = _date;
        this->time = _time;
        this->reason = _reason;
        this->status = "";
        this->patientName = _patientName;
        this->doctorName = _doctorName;
    }
    void updateStatus(string newStatus) { status = newStatus; }
    string getInfo() const {
        return "Appointment with Dr. " + doctorName + " | Patient: " + patientName + " | Date: " + date + " " + time + " | Reason: " + reason + " | Status: " + status;
    }
    string getPatientName() const { return patientName; }
};

// ================= Patient Base Class =================
class Patient {
protected:
    string name;
    int id;
    int age;
    vector<string> history;

public:
    Patient(string _name, int _id, int _age){
        this->name = _name;
        this->id = _id;
        this->age = _age;
    }
    virtual void addHistory(string record) {
        history.push_back(record);
    }
    virtual void scheduleAppointment(vector<Appointment>& appointments, string date, string time, string reason, string doctorName) {
        appointments.push_back(Appointment(date, time, reason, name, doctorName));
        cout << "Appointment scheduled for patient " << name << " with Dr. " << doctorName << endl;
    }
    virtual void displayInfo() const {
        cout << "Patient: " << name << " | ID: " << id << " | Age: " << age << endl;
        cout << "Medical History: ";
        if (history.empty()) cout << "None";
        else {
            for (auto &h : history) cout << h << "; ";
        }
        cout << endl;
    }
    string getName() const { return name; }
};

// ================= Chronic Patient (Derived) =================
class ChronicPatient : public Patient {
private:
    string conditiontype;
    string lastcheckupdate;
public:
    ChronicPatient(string _name, int _id, int _age, string _condition, string _checkup) : Patient("", 0, 0){  // call base class with default values
    // Assign values manually
    this->name = _name;
    this->id = _id;
    this->age = _age;
    this->conditiontype = _condition;
    this->lastcheckupdate = _checkup;
}
    void scheduleAppointment(vector<Appointment>& appointments, string date, string time, string reason, string doctorName) override {
        cout << "Note: Chronic patients should schedule check-ups " << "at least every 3 months." << endl;
        appointments.push_back(Appointment(date, time, reason, name, doctorName));
        cout << "Chronic appointment scheduled for " << name << " (Condition: " << conditiontype << ")" << endl;
    }

    void displayInfo() const override {
        Patient::displayInfo();
        cout << "Condition: " << conditiontype << " | Last Checkup: " << lastcheckupdate << endl;
    }
};

// ================= Doctor Class =================
class Doctor {
private:
    string name;
    int id;
    string specialty;
    vector<Appointment*> assignedappointments;

public:
    Doctor(string _name, int _id, string _specialty){
        this->name = _name;
        this->id = _id;
        this->specialty = _specialty;
    }
    void assignAppointment(Appointment& app) {
        assignedappointments.push_back(&app);
    }
    void updateAppointmentStatus(int index, string status) {
        if (index >= 0 && index < (int)assignedappointments.size()) {
            assignedappointments[index]->updateStatus(status);
            cout << "Appointment status updated by Dr. " << name << endl;
        } else {
            cout << "Invalid appointment index." << endl;
        }
    }
    void displayInfo() const {
        cout << "Doctor: " << name << " | ID: " << id << " | Specialty: " << specialty << endl;
        cout << "Appointments:" << endl;
        if (assignedappointments.empty()) {
            cout << "None" << endl;
        }
        else {
            for (size_t i = 0; i < assignedappointments.size(); i++) {
                cout << i + 1 << ". " << assignedappointments[i]->getInfo() << endl;
            }
        }
    }
    string getName() const { return name; }
};

// ================= Main =================
int main() {
    vector<Appointment> appointments;

    // Create doctors
    Doctor doc1("Smith", 101, "Cardiology");
    Doctor doc2("Johnson", 102, "General Practice");

    // Create patients
    Patient p1("Alice", 1, 25);
    ChronicPatient cp1("Bob", 2, 50, "Diabetes", "2025-06-01");

    // Schedule appointments
    p1.scheduleAppointment(appointments, "2025-09-15", "10:00", "Regular Checkup", doc2.getName());
    cp1.scheduleAppointment(appointments, "2025-09-20", "14:00", "Diabetes Follow-up", doc1.getName());

    // Assign appointments to doctors
    doc2.assignAppointment(appointments[0]);
    doc1.assignAppointment(appointments[1]);

    // Update status
    doc2.updateAppointmentStatus(0, "Completed");
    doc1.updateAppointmentStatus(0, "Scheduled");

    //Add history records
    p1.addHistory("2024-05-10: Flu vaccination");
    cp1.addHistory("2024-06-15: Blood sugar test");
    
    // Display info
    cout << "\n--- Patients ---" << endl;
    p1.displayInfo();
    cp1.displayInfo();

    cout << "\n--- Doctors ---" << endl;
    doc1.displayInfo();
    doc2.displayInfo();

    cout << "\n--- All Appointments ---" << endl;
    for (auto &a : appointments) {
        cout << a.getInfo() << endl;
    }

    return 0;
}
