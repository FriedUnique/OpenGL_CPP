#pragma once
#include "Buffers/buffer.h"




inline bool isGLError() {
	bool hasError = false;
	while (GLenum error = glGetError()) {
		std::cout << "GL error [" << error << "]" << std::endl;
		hasError = true;
	}
	return hasError;
}








#include <cmath>
#include <cstdint>
#include <array>

//noise from AI

namespace noise {

    // Constants (exact values from libnoise)
    constexpr double F3 = 1.0 / 3.0;
    constexpr double G3 = 1.0 / 6.0;
    constexpr double G33 = -0.5; // G3 * 3

    // Fast floor (avoids std::floor for performance)
    inline int FastFloor(double x) {
        int xi = static_cast<int>(x);
        return (x < xi) ? (xi - 1) : xi;
    }

    // Permutation table (256 entries, repeated)
    static constexpr std::array<uint8_t, 512> perm = { {
        151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,140,36,103,30,69,142,8,99,37,240,21,10,23,
        190,6,148,247,120,234,75,0,26,197,62,94,252,219,203,117,35,11,32,57,177,33,88,237,149,56,87,174,20,
        125,136,171,168,68,175,74,165,71,134,139,48,27,166,77,146,158,231,83,111,229,122,60,211,133,230,220,
        105,92,41,55,46,245,40,244,102,143,54,65,25,63,161,1,216,80,73,209,76,132,187,208,89,18,169,200,196,
        135,130,116,188,159,86,164,100,109,198,173,186,3,64,52,217,226,250,124,123,5,202,38,147,118,126,255,
        82,85,212,207,206,59,227,47,16,58,17,182,189,28,42,223,183,170,213,119,248,152,2,44,154,163,70,221,
        153,101,155,167,43,172,9,129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,104,218,246,97,228,
        251,34,242,193,238,210,144,12,191,179,162,241,81,51,145,235,249,14,239,107,49,192,214,31,181,199,106,
        157,184,84,204,176,115,121,50,45,127,4,150,254,138,236,205,93,222,114,67,29,24,72,243,141,128,195,
        78,66,215,61,156,180,
        // Repeat the table
        151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,140,36,103,30,69,142,8,99,37,240,21,10,23,
        190,6,148,247,120,234,75,0,26,197,62,94,252,219,203,117,35,11,32,57,177,33,88,237,149,56,87,174,20,
        125,136,171,168,68,175,74,165,71,134,139,48,27,166,77,146,158,231,83,111,229,122,60,211,133,230,220,
        105,92,41,55,46,245,40,244,102,143,54,65,25,63,161,1,216,80,73,209,76,132,187,208,89,18,169,200,196,
        135,130,116,188,159,86,164,100,109,198,173,186,3,64,52,217,226,250,124,123,5,202,38,147,118,126,255,
        82,85,212,207,206,59,227,47,16,58,17,182,189,28,42,223,183,170,213,119,248,152,2,44,154,163,70,221,
        153,101,155,167,43,172,9,129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,104,218,246,97,228,
        251,34,242,193,238,210,144,12,191,179,162,241,81,51,145,235,249,14,239,107,49,192,214,31,181,199,106,
        157,184,84,204,176,115,121,50,45,127,4,150,254,138,236,205,93,222,114,67,29,24,72,243,141,128,195,
        78,66,215,61,156,180
    } };

    // Gradient coordinate lookup (3D)
    inline double GradCoord3D(int seed, int x, int y, int z, double xd, double yd, double zd) {
        // --- SAFE INDEXING: convert to unsigned, mask, wrap ---
        uint32_t xi = static_cast<uint32_t>(x) & 0xFF;
        uint32_t yi = static_cast<uint32_t>(y) & 0xFF;
        uint32_t zi = static_cast<uint32_t>(z) & 0xFF;

        uint32_t hash = perm[xi];
        hash = perm[(hash + perm[yi]) & 0xFF];
        hash = perm[(hash + perm[zi]) & 0xFF];

        hash ^= static_cast<uint32_t>(seed) & 0xFF;
        hash &= 0xFF;

        // Gradient selection
        switch (hash % 12) {
        case 0:  return  xd + yd;
        case 1:  return -xd + yd;
        case 2:  return  xd - yd;
        case 3:  return -xd - yd;
        case 4:  return  xd + zd;
        case 5:  return -xd + zd;
        case 6:  return  xd - zd;
        case 7:  return -xd - zd;
        case 8:  return  yd + zd;
        case 9:  return -yd + zd;
        case 10: return  yd - zd;
        case 11: return -yd - zd;
        default: return 0;
        }
    }


    inline double SingleSimplex(int seed, double x, double y, double z) {

        // modified coordinates, skewed
        double t = (x + y + z) * F3;
        int i = FastFloor(x + t);
        int j = FastFloor(y + t);
        int k = FastFloor(z + t);

        t = (i + j + k) * G3;
        double x0 = x - (i - t);
        double y0 = y - (j - t);
        double z0 = z - (k - t);

        // Determine which simplex we are in
        int i1, j1, k1; // Offsets for second corner
        int i2, j2, k2; // Offsets for third corner

        if (x0 >= y0) {
            if (y0 >= z0) {
                i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 1; k2 = 0; // X Y Z order
            }
            else if (x0 >= z0) {
                i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 0; k2 = 1; // X Z Y order
            }
            else {
                i1 = 0; j1 = 0; k1 = 1; i2 = 1; j2 = 0; k2 = 1; // Z X Y order
            }
        }
        else {
            if (y0 < z0) {
                i1 = 0; j1 = 0; k1 = 1; i2 = 0; j2 = 1; k2 = 1; // Z Y X order
            }
            else if (x0 < z0) {
                i1 = 0; j1 = 1; k1 = 0; i2 = 0; j2 = 1; k2 = 1; // Y Z X order
            }
            else {
                i1 = 0; j1 = 1; k1 = 0; i2 = 1; j2 = 1; k2 = 0; // Y X Z order
            }
        }

        // Offsets for other corners
        double x1 = x0 - i1 + G3;
        double y1 = y0 - j1 + G3;
        double z1 = z0 - k1 + G3;
        double x2 = x0 - i2 + 2.0 * G3;
        double y2 = y0 - j2 + 2.0 * G3;
        double z2 = z0 - k2 + 2.0 * G3;
        double x3 = x0 - 1.0 + 3.0 * G3; // = x0 + G33
        double y3 = y0 - 1.0 + 3.0 * G3;
        double z3 = z0 - 1.0 + 3.0 * G3;

        // Work out the hashed gradient indices
        double n0, n1, n2, n3;

        t = 0.6 - x0 * x0 - y0 * y0 - z0 * z0;
        if (t < 0.0) n0 = 0.0;
        else {
            t *= t;
            n0 = t * t * GradCoord3D(seed, i, j, k, x0, y0, z0);
        }

        t = 0.6 - x1 * x1 - y1 * y1 - z1 * z1;
        if (t < 0.0) n1 = 0.0;
        else {
            t *= t;
            n1 = t * t * GradCoord3D(seed, i + i1, j + j1, k + k1, x1, y1, z1);
        }

        t = 0.6 - x2 * x2 - y2 * y2 - z2 * z2;
        if (t < 0.0) n2 = 0.0;
        else {
            t *= t;
            n2 = t * t * GradCoord3D(seed, i + i2, j + j2, k + k2, x2, y2, z2);
        }

        t = 0.6 - x3 * x3 - y3 * y3 - z3 * z3;
        if (t < 0.0) n3 = 0.0;
        else {
            t *= t;
            n3 = t * t * GradCoord3D(seed, i + 1, j + 1, k + 1, x3, y3, z3);
        }

        // Add contributions from each corner
        return 32.0 * (n0 + n1 + n2 + n3);
    }

} // namespace noise

