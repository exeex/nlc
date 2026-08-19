#include "sigmoid.ref.hpp"

#include <algorithm>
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
  const double xd = static_cast<double>(x);
  if (xd >= 0.0) {
    return static_cast<float>(1.0 / (1.0 + std::exp(-xd)));
  }
  const double e = std::exp(xd);
  return static_cast<float>(e / (1.0 + e));
}

bool nearly_equal(float actual, float expected) {
  if (std::isnan(expected)) {
    return std::isnan(actual);
  }
  if (std::isinf(expected)) {
    return actual == expected;
  }

  const float diff = std::fabs(actual - expected);
  const float rel = diff / std::max(std::fabs(expected), std::numeric_limits<float>::min());
  return diff <= example::sigmoid::SigmoidRefConfig::kAbsTolerance ||
         rel <= example::sigmoid::SigmoidRefConfig::kRelTolerance;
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
  std::cout << "{\"case\":\"" << c.name << "\",\"input\":{\"x\":";
  write_float(c.x);
  std::cout << "},\"expected\":{\"y\":";
  write_float(oracle(c.x));
  std::cout << "}}\n";
}

std::vector<Case> make_cases() {
  constexpr float ln2 = 0.69314718055994530942f;
  constexpr float half_ln2 = 0.34657359027997265471f;
  const float toward_negative = -std::numeric_limits<float>::infinity();
  const float toward_positive = std::numeric_limits<float>::infinity();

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
      {"negative_ln2", -ln2},
      {"negative_half_ln2", -half_ln2},
      {"positive_half_ln2", half_ln2},
      {"positive_ln2", ln2},
      {"positive_one", 1.0f},
      {"range_max", 10.0f},
      {"just_below_zero", std::nextafter(0.0f, toward_negative)},
      {"just_above_zero", std::nextafter(0.0f, toward_positive)},
      {"neg_half_ln2_below", std::nextafter(-half_ln2, toward_negative)},
      {"neg_half_ln2_above", std::nextafter(-half_ln2, toward_positive)},
      {"pos_half_ln2_below", std::nextafter(half_ln2, toward_negative)},
      {"pos_half_ln2_above", std::nextafter(half_ln2, toward_positive)},
      {"neg_three_half_ln2_below", std::nextafter(-1.5f * ln2, toward_negative)},
      {"neg_three_half_ln2_above", std::nextafter(-1.5f * ln2, toward_positive)},
      {"pos_three_half_ln2_below", std::nextafter(1.5f * ln2, toward_negative)},
      {"pos_three_half_ln2_above", std::nextafter(1.5f * ln2, toward_positive)},
  };

  std::mt19937 rng(0);
  std::uniform_real_distribution<float> dist(example::sigmoid::SigmoidRefConfig::kInputMin,
                                             example::sigmoid::SigmoidRefConfig::kInputMax);
  for (int i = 0; i < 1024; ++i) {
    cases.push_back({"random_" + std::to_string(i), dist(rng)});
  }
  return cases;
}

}  // namespace

int main(int argc, char** argv) {
  const bool check_only = argc > 1 && std::string(argv[1]) == "--check";
  const std::vector<Case> cases = make_cases();

  if (check_only) {
    for (const Case& c : cases) {
      const float actual = example::sigmoid::sigmoid_scalar_ref(c.x);
      const float expected = oracle(c.x);
      if (!nearly_equal(actual, expected)) {
        std::cerr << "mismatch " << c.name << " x=" << std::setprecision(9) << c.x
                  << " actual=" << actual << " expected=" << expected << "\n";
        return EXIT_FAILURE;
      }
    }
    return EXIT_SUCCESS;
  }

  std::cout << "{\"meta\":{\"unit\":\"sigmoid\",\"oracle\":\"stable piecewise "
               "std::exp(double) cast to float\",\"oracle_library\":\"C++ standard "
               "library host libm\",\"dtype\":\"f32\",\"cast_policy\":\"f32 to f64, "
               "compute in f64, cast result to f32\",\"platform\":\"IEEE-754 binary32 "
               "and binary64\",\"abs_error\":1e-5,\"rel_error\":1e-5,"
               "\"ulp_error\":null,\"seed\":0,\"domain\":\"finite f32 [-10,10] plus "
               "special cases\",\"case_count\":"
            << cases.size() << "}}\n";
  for (const Case& c : cases) {
    write_case(c);
  }
  return EXIT_SUCCESS;
}
