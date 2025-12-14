#include "qkd_sim.hpp"
#include <iostream>

QuantumChannel::QuantumChannel(double noise, double eve_rate) 
    : noise_rate(noise), eavesdrop_rate(eve_rate) {
    std::random_device rd;
    rng.seed(rd());
}

void QuantumChannel::transmit(Photon &p) {
    std::uniform_real_distribution<> dis(0.0, 1.0);
    std::uniform_int_distribution<> coin(0, 1);

    if (dis(rng) < eavesdrop_rate) {
        Basis eve_basis = (Basis)coin(rng);
        if (eve_basis == p.basis) {
        } else {
            p.bit = (Bit)coin(rng);
            p.basis = eve_basis;
        }
    }

    if (dis(rng) < noise_rate) {
        p.bit = (Bit)coin(rng);
    }
}

QKDSimulator::Result QKDSimulator::run_simulation(int num_photons) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> coin(0, 1);

    std::vector<Basis> alice_bases;
    std::vector<Bit> alice_bits;
    std::vector<Basis> bob_bases;
    std::vector<Bit> bob_measurements;

    for(int i=0; i<num_photons; i++) {
        Basis a_bas = (Basis)coin(gen);
        Bit a_bit = (Bit)coin(gen);
        alice_bases.push_back(a_bas);
        alice_bits.push_back(a_bit);

        Photon p(a_bas, a_bit);

        channel.transmit(p);

        Basis b_bas = (Basis)coin(gen);
        bob_bases.push_back(b_bas);

        Bit measured_bit;
        if (b_bas == p.basis) {
            measured_bit = p.bit;
        } else {
            measured_bit = (Bit)coin(gen);
        }
        bob_measurements.push_back(measured_bit);
    }

    int sifted_count = 0;
    int errors = 0;

    for(int i=0; i<num_photons; i++) {
        if (alice_bases[i] == bob_bases[i]) {
            sifted_count++;
            if (alice_bits[i] != bob_measurements[i]) {
                errors++;
            }
        }
    }

    Result res;
    res.total_bits = num_photons;
    res.sifted_bits = sifted_count;
    res.error_bits = errors;
    res.qber = sifted_count > 0 ? (double)errors / sifted_count : 0.0;
    
    return res;
}