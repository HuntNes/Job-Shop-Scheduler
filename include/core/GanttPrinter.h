#pragma once

#include "Models.h"

/**
 * GanttPrinter:
 * Decode edilmiş bir çözümü ASCII Gantt formatında yazdırır.
 */
class GanttPrinter {
public:
    /**
     * Konsola ASCII Gantt çıktısı basar.
     *
     * @param instance startTime / endTime dolu ProblemInstance
     */
    static void print(const ProblemInstance& instance);
};