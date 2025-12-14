#ifndef QKD_SIM_HPP
#define QKD_SIM_HPP

#include <vector>
#include <string>
#include <random>

enum Basis { RECTILINEAR = 0, DIAGONAL = 1 };
enum Bit { ZERO = 0, ONE = 1 };

class Photon {
public:
    Basis basis;
    Bit bit;
    bool collapsed;

    Photon(Basis b, Bit v) : basis(b), bit(v), collapsed(false) {}
};

class QuantumChannel {
private:
    double noise_rate;
    double eavesdrop_rate;
    std::mt19937 rng;

public:
    QuantumChannel(double noise, double eve_rate);
    void transmit(Photon &p);
};

class QKDSimulator {
    QuantumChannel channel;
public:
    QKDSimulator(double noise, double eve) : channel(noise, eve) {}
    
    struct Result {
        int total_bits;
        int sifted_bits;
        int error_bits;
        double qber;
    };

    Result run_simulation(int num_photons);
};

#endif