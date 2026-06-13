#include "exp.ref.hpp"

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

namespace {

struct Case {
  std::string name;
  float x;
};

float oracle(float x) {
  return static_cast<float>(std::exp(static_cast<double>(x)));
}

bool nearly_equal(float actual, float expected) {
  if (std::isnan(expected)) {
    return std::isnan(actual);
  }
  if (std::isinf(expected)) {
    return actual == expected;
  }

  const float diff = std::fabs(actual - expected);
  const float rel = diff / std::max(std::fabs(expected), 1.0f);
  return diff <= example::exp::ExpRefConfig::kAbsTolerance ||
         rel <= example::exp::ExpRefConfig::kRelTolerance;
}

void write_float(float value) {
  if (std::isnan(value)) {
    std::cout << "\"nan\"";
  } else if (value == std::numeric_limits<float>::infinity()) {
    std::cout << "\"inf\"";
  } else if (value == -std::numeric_limits<float>::infinity()) {
    std::cout << "\"-inf\"";
  } else {
    std::cout << std::setprecision(9) << value;
  }
}

void write_case(const Case& c) {
  const float expected = oracle(c.x);
  std::cout << "{\"case\":\"" << c.name << "\",\"input\":{\"x\":";
  write_float(c.x);
  std::cout << "},\"expected\":{\"y\":";
  write_float(expected);
  std::cout << "}}\n";
}

}  // namespace

int main(int argc, char** argv) {
  const bool check_only = argc > 1 && std::string(argv[1]) == "--check";

  std::vector<Case> cases = {
      {"nan", std::numeric_limits<float>::quiet_NaN()},
      {"positive_inf", std::numeric_limits<float>::infinity()},
      {"negative_inf", -std::numeric_limits<float>::infinity()},
      {"positive_zero", 0.0f},
      {"negative_zero", -0.0f},
      {"min_positive_subnormal", std::numeric_limits<float>::denorm_min()},
      {"negative_min_subnormal", -std::numeric_limits<float>::denorm_min()},
      {"range_min", -10.0f},
      {"negative_one", -1.0f},
      {"negative_ln2", -0.69314718055994530942f},
      {"negative_half_ln2", -0.34657359027997265471f},
      {"positive_half_ln2", 0.34657359027997265471f},
      {"positive_ln2", 0.69314718055994530942f},
      {"positive_one", 1.0f},
      {"range_max", 10.0f},
      {"boundary_neg_3_half_ln2", -1.0397207708399179f},
      {"boundary_pos_3_half_ln2", 1.0397207708399179f},
  };

  std::mt19937 rng(0);
  std::uniform_real_distribution<float> dist(example::exp::ExpRefConfig::kInputMin,
                                             example::exp::ExpRefConfig::kInputMax);
  for (int i = 0; i < 1024; ++i) {
    cases.push_back({"random_" + std::to_string(i), dist(rng)});
  }

  if (check_only) {
    for (const Case& c : cases) {
      const float actual = example::exp::exp_scalar_ref(c.x);
      const float expected = oracle(c.x);
      if (!nearly_equal(actual, expected)) {
        std::cerr << "mismatch " << c.name << " x=" << std::setprecision(9) << c.x
                  << " actual=" << actual << " expected=" << expected << "\n";
        return EXIT_FAILURE;
      }
    }
    return EXIT_SUCCESS;
  }

  std::cout << "{\"meta\":{\"unit\":\"exp\",\"oracle\":\"std::exp(double) cast to "
               "float\",\"abs_error\":1e-5,\"rel_error\":1e-5,\"ulp_error\":null,"
               "\"seed\":0,\"domain\":\"finite f32 [-10,10] plus special cases\","
               "\"case_count\":"
            << cases.size() << "}}\n";
  for (const Case& c : cases) {
    write_case(c);
  }
  return EXIT_SUCCESS;
}
