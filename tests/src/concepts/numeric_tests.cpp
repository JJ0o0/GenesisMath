#include <genesis/concepts/numeric.hpp>
#include <cstddef>
#include <string>

using namespace genesis::math;

struct CustomStruct {};
enum CustomEnum { Value };
enum class CustomScopedEnum { Value };

static_assert(
    Numeric<float> 
    && Numeric<double> 
    && Numeric<long double>, 
    "Floating-point types should be accepted"
);

static_assert(
    Numeric<short> 
    && Numeric<int> 
    && Numeric<long> 
    && Numeric<long long>, 
    "Signed integral types should be accepted"
);
static_assert(
    Numeric<unsigned short> 
    && Numeric<unsigned int> 
    && Numeric<unsigned long> 
    && Numeric<unsigned long long>, 
    "Unsigned integral types should be accepted"
);

static_assert(
    Numeric<signed char>
    && Numeric<unsigned char>,
    "Character-sized integer types should be accepted"
);

static_assert(
    !Numeric<bool>, 
    "Boolean types should be rejected"
);

static_assert(
    !Numeric<char>
    && !Numeric<wchar_t>
    && !Numeric<char8_t>
    && !Numeric<char16_t>
    && !Numeric<char32_t>,
    "Characters should be rejected"
);

static_assert(
    !Numeric<const int>
    && !Numeric<volatile float>
    && !Numeric<const volatile double>,
    "CV-qualified types should be rejected"
);

static_assert(
    !Numeric<int*> 
    && !Numeric<float*> 
    && !Numeric<void*>, 
    "Pointers should be rejected"
);

static_assert(
    !Numeric<int&>
    && !Numeric<float&&>
    && !Numeric<const int&>, 
    "References should be rejected"
);

static_assert(
    !Numeric<int[4]>
    && !Numeric<float[16]>,
    "Arrays should be rejected"
);

static_assert(
    !Numeric<void>
    && !Numeric<std::string>
    && !Numeric<std::nullptr_t>,
    "Other types should be rejected"
);

static_assert(
    !Numeric<CustomStruct>
    && !Numeric<CustomEnum>
    && !Numeric<CustomScopedEnum>,
    "User-defined types should be rejected"
);