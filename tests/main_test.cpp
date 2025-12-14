#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

extern "C" {
    #include "../src/pqc_core.h"
}

#include "../src/qkd_sim.hpp"

void test_pqc() {
    std::cout << "=== Testing PQC (Lattice-based LWE) ===" << std::endl;
    uint8_t pk[2048], sk[2048];
    uint8_t ct[2048];
    uint8_t ss_alice[32], ss_bob[32];

    pqc_keygen(pk, sk);
    std::cout << "[Alice] Generated Keys." << std::endl;

    pqc_encaps(pk, ct, ss_bob);
    std::cout << "[Bob] Encapsulated Shared Secret." << std::endl;

    pqc_decaps(ct, sk, ss_alice);
    std::cout << "[Alice] Decapsulated Ciphertext." << std::endl;

    bool match = true;
    int diff_bits = 0;
    for(int i=0; i<32; i++) {
        if (ss_alice[i] != ss_bob[i]) match = false;
        for(int b=0; b<8; b++) {
            if (((ss_alice[i] >> b) & 1) != ((ss_bob[i] >> b) & 1)) diff_bits++;
        }
    }

    std::cout << "Shared Secret Match: " << (match ? "YES" : "NO") << std::endl;
    if(!match) std::cout << "Bit errors: " << diff_bits << " (Due to LWE noise logic)" << std::endl;
    std::cout << "---------------------------------------" << std::endl;
}

void test_qkd_and_export() {
    std::cout << "=== Testing QKD (BB84 Simulation) ===" << std::endl;
    std::ofstream csv_file("qkd_results.csv");
    csv_file << "eve_rate,qber\n";

    double noise = 0.01;
    int photons = 5000;

    for (double eve = 0.0; eve <= 1.0; eve += 0.05) {
        QKDSimulator sim(noise, eve);
        auto res = sim.run_simulation(photons);
        
        std::cout << "Eve Rate: " << eve 
                  << " | Sifted: " << res.sifted_bits 
                  << " | Errors: " << res.error_bits 
                  << " | QBER: " << res.qber << std::endl;
                  
        csv_file << eve << "," << res.qber << "\n";
    }
    csv_file.close();
    std::cout << "Data saved to qkd_results.csv" << std::endl;
}

int main() {
    test_pqc();
    test_qkd_and_export();
    return 0;
}