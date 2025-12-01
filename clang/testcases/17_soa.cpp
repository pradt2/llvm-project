#include <cstring>
#include <iostream>

struct Data {
  float a, b, c, d;
};

void doWork(Data *dataLocal, Data *dataActive, int size) {
  [[clang::soa_conversion_target("dataLocal")]]
  [[clang::soa_conversion_truncate_mantissa(16)]]
  for (int i = 0; i < size; i++) {

    [[clang::soa_conversion_target("dataActive")]]
    [[clang::soa_conversion_truncate_mantissa(16)]]
    [[clang::soa_conversion_hoist(1)]]
    for (int j = 0; j < size; j++) {
      dataLocal[i].a += dataActive[i].b;
    }
  }
}

int main() {
    const int size = 3;
    Data dataLocal[size];
    Data dataActive[size];

    // Simple, known values. We're not testing numerical precision yet,
    // just ensuring correct data flow, transformation, and accumulation.
    dataLocal[0] = {10, 0, 0, 0};
    dataLocal[1] = {20, 0, 0, 0};
    dataLocal[2] = {30, 0, 0, 0};

    dataActive[0] = {0, 1, 0, 0};
    dataActive[1] = {0, 2, 0, 0};
    dataActive[2] = {0, 3, 0, 0};

    std::cout << "Before doWork:\n";
    for (int i = 0; i < size; i++) {
        std::cout << "  dataLocal[" << i << "].a = " << dataLocal[i].a << "\n";
    }

    doWork(dataLocal, dataActive, size);

    std::cout << "\nAfter doWork:\n";
    for (int i = 0; i < size; i++) {
        std::cout << "  dataLocal[" << i << "].a = " << dataLocal[i].a << "\n";
    }
}
