#include "core/InputParser.h"

#include <fstream>
#include <stdexcept>
#include <string>
#include <utility> // std::move

#include "external/nlohmann/json.hpp"
#include "data_structures/LinkedList.h"

using json = nlohmann::json;

static void require(bool cond, const std::string& msg) {
    if (!cond) throw std::runtime_error("Input error: " + msg);
}

static bool whitespaceOnly(const std::string& s) {
    for (char c : s) {
        if (!(c == ' ' || c == '\t' || c == '\n' || c == '\r'))
            return false;
    }
    return true;
}

static bool containsId(const LinkedList<std::string>& list, const std::string& id) {
    for (Node<std::string>* n = list.getHead(); n; n = n->next) {
        if (n->data == id)
            return true;
    }
    return false;
}

ProblemInstance InputParser::parseFromJsonFile(const std::string& filePath) {
    std::ifstream in(filePath);
    require(in.good(), "Cannot open file: " + filePath);

    json j;
    in >> j;

    require(j.is_object(), "root must be a JSON object");
    require(j.contains("machines") && j["machines"].is_array(),
            "`machines` must be an array");
    require(j.contains("jobs") && j["jobs"].is_array(),
            "`jobs` must be an array");

    ProblemInstance inst;

    // --------------------
    // Machines
    // --------------------
    LinkedList<std::string> machineIds;

    for (const auto& m : j["machines"]) {
        require(m.is_string(), "each machine id must be a string");
        std::string mid = m.get<std::string>();

        require(!mid.empty() && !whitespaceOnly(mid),
                "machine id cannot be empty/whitespace");
        require(!containsId(machineIds, mid),
                "duplicate machine id: " + mid);

        machineIds.pushBack(mid);
        inst.machines.pushBack(Machine(std::move(mid)));
    }

    require(!inst.machines.empty(), "machines list cannot be empty");

    // --------------------
    // Jobs
    // --------------------
    LinkedList<std::string> jobIds;

    for (const auto& job : j["jobs"]) {
        require(job.is_object(), "each job must be an object");
        require(job.contains("id") && job["id"].is_string(),
                "job missing string `id`");

        std::string jid = job["id"].get<std::string>();
        require(!jid.empty() && !whitespaceOnly(jid),
                "job id cannot be empty/whitespace");
        require(!containsId(jobIds, jid),
                "duplicate job id: " + jid);

        jobIds.pushBack(jid);

        require(job.contains("operations") && job["operations"].is_array(),
                "job " + jid + " missing `operations` array");

        const auto& opsJson = job["operations"];
        require(!opsJson.empty(),
                "job " + jid + " operations cannot be empty");

        Job newJob(jid);

        int idx = 0;
        for (const auto& op : opsJson) {
            require(op.is_object(),
                    "job " + jid + " op must be object");

            require(op.contains("machine") && op["machine"].is_string(),
                    "job " + jid + " op missing string `machine`");
            require(op.contains("duration") && op["duration"].is_number_integer(),
                    "job " + jid + " op missing int `duration`");

            std::string mid = op["machine"].get<std::string>();
            int dur = op["duration"].get<int>();

            require(!mid.empty() && !whitespaceOnly(mid),
                    "machine id cannot be empty/whitespace");
            require(containsId(machineIds, mid),
                    "unknown machine " + mid + " in job " + jid);
            require(dur > 0,
                    "duration must be > 0 in job " + jid);

            newJob.operations.pushBack(
                Operation(jid, idx, std::move(mid), dur)
            );
            idx++;
        }

        inst.jobs.pushBack(std::move(newJob));
    }

    require(!inst.jobs.empty(), "jobs list cannot be empty");
    return inst; // move (C++17 NRVO / move semantics)
}