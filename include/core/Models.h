#pragma once

#include <string>
#include <sstream>
#include "data_structures/LinkedList.h"

// --------------------
// Operation Key
// --------------------
struct OpKey {
    std::string jobId;
    int opIndex;

    bool operator==(const OpKey& other) const {
        return jobId == other.jobId && opIndex == other.opIndex;
    }
};

// --------------------
// Operation
// --------------------
struct Operation {
    std::string jobId;
    int index;
    std::string machineId;
    int duration;

    int startTime = -1;
    int endTime   = -1;

    Operation(std::string j, int i, std::string m, int d)
        : jobId(j), index(i), machineId(m), duration(d) {}

    bool operator==(const Operation& other) const {
        return jobId == other.jobId && index == other.index;
    }

    bool hasPredecessor() const {
        return index > 0;
    }

    OpKey predecessor() const {
        return {jobId, index - 1};
    }

    std::string toString() const {
        std::ostringstream os;
        os << "Op(" << jobId << "#" << index
           << ", M=" << machineId
           << ", dur=" << duration << ")";
        return os.str();
    }
};

// --------------------
// Job
// --------------------
struct Job {
    std::string id;
    LinkedList<Operation> operations;

    explicit Job(std::string jid) : id(jid) {}

    int totalProcessingTime() const {
        int sum = 0;
        for (Node<Operation>* n = operations.getHead(); n; n = n->next) {
            sum += n->data.duration;
        }
        return sum;
    }
};

// --------------------
// Machine
// --------------------
struct Machine {
    std::string id;
    LinkedList<OpKey> sequence;

    explicit Machine(std::string mid) : id(mid) {}
};

// --------------------
// Time window
// --------------------
struct TimeWindow {
    int start;
    int end;
};

// --------------------
// Schedule
// --------------------
struct Schedule {
    LinkedList<std::string> machineIds;
    LinkedList<OpKey> machineSequence;   // flattened (machineId + opKey handled elsewhere)
    LinkedList<Operation*> scheduledOps;
};

// --------------------
// Problem Instance
// --------------------
struct ProblemInstance {
    LinkedList<Job> jobs;
    LinkedList<Machine> machines;

    // NON-const (değiştirmek isteyenler için)
    Job* findJob(const std::string& id) {
        for (Node<Job>* n = jobs.getHead(); n; n = n->next)
            if (n->data.id == id)
                return &n->data;
        return nullptr;
    }

    Machine* findMachine(const std::string& id) {
        for (Node<Machine>* n = machines.getHead(); n; n = n->next)
            if (n->data.id == id)
                return &n->data;
        return nullptr;
    }

    // CONST overload (decoder, analyzer, vs. için)
    const Job* findJob(const std::string& id) const {
        for (Node<Job>* n = jobs.getHead(); n; n = n->next)
            if (n->data.id == id)
                return &n->data;
        return nullptr;
    }

    const Machine* findMachine(const std::string& id) const {
        for (Node<Machine>* n = machines.getHead(); n; n = n->next)
            if (n->data.id == id)
                return &n->data;
        return nullptr;
    }
};