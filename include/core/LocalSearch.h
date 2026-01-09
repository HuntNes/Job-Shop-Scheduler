#pragma once

#include "Models.h"

/**
 * LocalSearch:
 * - Aynı makinedeki bitişik işlemleri swap eder
 * - Sadece makespan'i düşüren swap'ları kabul eder
 */
class LocalSearch {
public:
    /**
     * Local search uygular (adjacent swap).
     *
     * @param instance ProblemInstance (sequence ve operation times burada)
     * @param maxIterations Maksimum iterasyon sayısı
     * @return İyileştirilmiş makespan
     */
    static int improve(ProblemInstance& instance, int maxIterations = 50);
};