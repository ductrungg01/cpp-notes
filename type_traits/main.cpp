// Build: g++ -std=c++20 -Wall main.cpp -o main
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>
using namespace std;

// ---------------------------------------------------------------------------
// Demo 1: ask questions about a type
// ---------------------------------------------------------------------------
void demo1() {
    // These traits come from <type_traits>. They are not functions: the input is a
    // type inside < >, and the result is a constant known at compile time.
    // is_integral_v<int> is short for is_integral<int>::value.
    // cout prints a bool as 1 (true) or 0 (false).

    // Is T an integer type?
    cout << "Demo1  is_integral<int>      = " << is_integral_v<int> << '\n';
    cout << "Demo1  is_integral<double>   = " << is_integral_v<double> << '\n';

    // Is T a pointer type?
    cout << "Demo1  is_pointer<int*>      = " << is_pointer_v<int*> << '\n';

    // Are the two types exactly the same?
    // int32_t is just another name for int on this compiler, so this is 1.
    cout << "Demo1  is_same<int, int32_t> = " << is_same_v<int, int32_t> << '\n';
    // Adding const makes a different type, so this is 0.
    cout << "Demo1  is_same<int, const int> = " << is_same_v<int, const int> << '\n';

    // static_assert checks a condition at compile time: if it is true, nothing
    // happens; if it is false, the program does not compile.
    static_assert(is_integral_v<int>);
    // Uncomment to see the error "static assertion failed":
    // static_assert(is_integral_v<double>);
}

// ---------------------------------------------------------------------------
// Demo 2: write my own traits
// ---------------------------------------------------------------------------

// A trait is just a struct template. The compiler looks at the type inside < >
// and picks the version of the struct that matches it most closely.

// --- Trait 1: returns a bool (through ::value) ---

// Primary template: used for any T, the default answer is "no".
template <typename T>
struct MyIsPointer {
    // static: read it with ::value, no object needed.
    // constexpr: the value is known at compile time.
    static constexpr bool value = false;
};

// Specialization: used when the type looks like T*, the answer is "yes".
// Example: int* matches T* with T = int.
template <typename T>
struct MyIsPointer<T*> {
    static constexpr bool value = true;
};

// --- Trait 2: returns a type (through ::type) ---

// Primary template: nothing to remove, return T itself.
// Example: int -> T = int, so type = int.
template <typename T>
struct MyRemoveConst {
    using type = T;     // "type" is another name for T
};

// Specialization: used when the type looks like const T, return T without const.
// Example: const int matches const T with T = int, so type = int.
// The const belongs to the pattern, not to T, so returning T drops it.
template <typename T>
struct MyRemoveConst<const T> {
    using type = T;
};

// --- Practical use of remove_const ---

// Sums an array that may or may not be const.
// For a const int array, T = const int, so "T total" would be read-only and
// "total += ..." would not compile. Removing const gives a variable we can modify.
// remove_const_t<T> is the standard library version of MyRemoveConst<T>::type.
template <typename T>
auto sumArray(T* arr, int n) {
    // T total = 0; // Compile error when T = const int
    remove_const_t<T> total = 0;
    for (int i = 0; i < n; i++) total += arr[i];
    return total;
}

void demo2() {
    // int is not of the form T*  -> primary template -> 0
    cout << "Demo2  MyIsPointer<int>  = " << MyIsPointer<int>::value << '\n';
    // int* is of the form T*     -> specialization   -> 1
    cout << "Demo2  MyIsPointer<int*> = " << MyIsPointer<int*>::value << '\n';

    // MyRemoveConst returns a type, and a type cannot be printed with cout,
    // so compare it with the expected type instead.

    // int has no const     -> primary template -> int stays int
    cout << "Demo2  MyRemoveConst<int> is int       = "
         << is_same_v<MyRemoveConst<int>::type, int> << '\n';
    // const int has const  -> specialization   -> const int becomes int
    cout << "Demo2  MyRemoveConst<const int> is int = "
         << is_same_v<MyRemoveConst<const int>::type, int> << '\n';

    // The returned type can be used to declare a variable.
    // This line is the same as: int x = 5;
    MyRemoveConst<const int>::type x = 5;
    x = 10;     // OK: x is int, not const int
    cout << "Demo2  x = " << x << '\n';

    // Practical use: the same function works for both arrays.
    int a[3] = {1, 2, 3};
    const int b[3] = {4, 5, 6};
    cout << "Demo2  sumArray(a) = " << sumArray(a, 3) << '\n';  // T = int       -> 6
    cout << "Demo2  sumArray(b) = " << sumArray(b, 3) << '\n';  // T = const int -> 15
}

// ---------------------------------------------------------------------------
// Demo 3: choose code by type with if constexpr
// ---------------------------------------------------------------------------
// "if constexpr" (C++17) is an if that the compiler decides, not the running program.
// The condition must be known at compile time, which is always true for a trait.
//
// The compiler creates one describe() for each T. In each one it keeps only the
// branch that matches and discards the others. For T = int, only this is left:
//
//     string describe(const int& x) {
//         return "number " + to_string(x);
//     }
//
// A plain "if" keeps all the branches, so all of them must be valid for every T.
// For T = int that is a compile error, even though those branches would never run:
//     *x         -> an int cannot be dereferenced
//     string(x)  -> a string cannot be built from an int like this
template <typename T>
string describe(const T& x) {
    if constexpr (is_pointer_v<T>) {
        // Only compiled when T is a pointer, so *x is safe here.
        // describe(*x) calls describe again with the value behind the pointer:
        // describe(&n) -> "pointer to " + describe(42) -> "pointer to number 42"
        return "pointer to " + describe(*x);
    } else if constexpr (is_arithmetic_v<T>) {
        // Only compiled when T is a number (int, double, ...).
        return "number " + to_string(x);
    } else {
        // Everything else. In this demo: strings.
        return "text " + string(x);
    }
}

void demo3() {
    int n = 42;
    string s = "hi";

    cout << "Demo3  " << describe(n) << '\n';     // T = int    -> number 42
    cout << "Demo3  " << describe(s) << '\n';     // T = string -> text hi
    cout << "Demo3  " << describe(&n) << '\n';    // T = int*   -> pointer to number 42
}

// ---------------------------------------------------------------------------
// Demo 4: restrict which types a template accepts
// ---------------------------------------------------------------------------
template <typename T>
bool isEven(T x) {
    // Stop the compilation with a clear message if T is not an integer type.
    static_assert(is_integral_v<T>, "isEven() needs an integer type");
    return x % 2 == 0;
}

void demo4() {
    cout << "Demo4  isEven(10) = " << isEven(10) << '\n';     // T = int       -> 1
    cout << "Demo4  isEven(7)  = " << isEven(7) << '\n';      // T = int       -> 0
    cout << "Demo4  isEven(8LL) = " << isEven(8LL) << '\n';   // T = long long -> 1

    // Uncomment to see the error "isEven() needs an integer type":
    // isEven(2.5);     // T = double
}

// ---------------------------------------------------------------------------
// Demo 5: pick a faster algorithm when the type allows it
// ---------------------------------------------------------------------------
// is_trivially_copyable_v<T> asks: "can a T be copied by just copying its bytes, with
// no special code to run when it is copied, moved or destroyed?"
//
//   true  : - int, double, pointers, and arrays of such types
//           - a struct/class whose copy, move and destructor are all generated by the
//             compiler (or "= default"), with no virtual functions or virtual base
//             classes, and whose members and base classes are all trivially copyable
//             Example: struct Point { int x, y; }
//   false : - a hand-written copy/move constructor, copy/move assignment or destructor
//           - a virtual function or virtual base class
//           - a member or base class that is not trivially copyable
//             Example: struct Named { int x; string name; }
//
// string and vector are false because they have hand-written copy code: they own
// memory, and memcpy would make two objects point to (and later free) the same memory.
//
// Note: the compiler only checks whether such code exists, not what it does. So true
// means "memcpy gives the same result as a normal copy", not "always safe":
// struct { int* p; } is true, but both copies still point to the same int.
//
// A trait like this cannot be written with specialization as in demo 2: only the
// compiler knows how T is copied, so the library asks the compiler for the answer.

// Returns the name of the method used, so demo5() can print it.
template <typename T>
string copyArray(const T* src, T* dst, size_t n) {
    if constexpr (is_trivially_copyable_v<T>) {
        // Copying the raw bytes is enough, so copy the whole block at once.
        memcpy(dst, src, n * sizeof(T));
        return "memcpy";
    } else {
        // T may have special code to run, so copy each element with operator=.
        for (size_t i = 0; i < n; i++) dst[i] = src[i];
        return "one by one";
    }
}

void demo5() {
    int a[3] = {1, 2, 3};
    int b[3];
    cout << "Demo5  int    -> " << copyArray(a, b, 3) << '\n';     // memcpy
    cout << "Demo5  b = " << b[0] << ' ' << b[1] << ' ' << b[2] << '\n';

    string s[2] = {"hello", "world"};
    string t[2];
    cout << "Demo5  string -> " << copyArray(s, t, 2) << '\n';     // one by one
    cout << "Demo5  t = " << t[0] << ' ' << t[1] << '\n';
}

// ---------------------------------------------------------------------------
// Demo 6: custom trait, "does T have a .size() member?"
// ---------------------------------------------------------------------------
// Idea: there are two versions, as in demo 2. The "yes" version must be chosen only when
// the expression x.size() is valid for an x of type T. Three tools make that possible:
//
// declval<T>()   Pretends to give an object of type T, without creating one.
//                It works even if T has no default constructor. It can only be used
//                where code is checked but never run, such as inside decltype.
//                Example: declval<string>().size() means "call size() on some string".
//
// decltype(expr) Gives the type of an expression, without running it.
//                Example: decltype(1 + 2.5) is double.
//
// void_t<X>      Is always void, whatever type X is, as long as X is valid.
//                It is used only to check that X is valid.
//                Example: void_t<int> is void.
//
// Together: void_t<decltype(declval<T>().size())>
//     T = string -> size() exists         -> the whole thing is void
//     T = int    -> size() does not exist -> the whole thing is invalid
//
// When it is invalid, the compiler does not report an error. It only ignores that
// version and uses the other one. This rule is called SFINAE
// (Substitution Failure Is Not An Error).

// --- C++17 way: void_t ---

// "typename = void" is a second parameter with a default value, so HasSize<int> really
// means HasSize<int, void>. That void is what the void_t below has to match.

// Primary template: used when T has no .size(), the answer is "no".
template <typename T, typename = void>
struct HasSize {
    static constexpr bool value = false;
};

// Specialization: used only when the expression t.size() is valid for a T object.
// If it is not valid, the compiler skips this version instead of reporting an error.
template <typename T>
struct HasSize<T, void_t<decltype(declval<T>().size())>> {
    static constexpr bool value = true;
};

// --- C++20 way: concept ---

// A concept is a named yes/no question about a type, checked at compile time.
// requires(T x) { x.size(); } means: "given an x of type T, is x.size() valid?"
// Like declval, x is only pretend: nothing is created and size() is never called.
// This replaces both structs above, and declval, decltype and void_t.
// The result is already a bool, so there is no ::value.
template <typename T>
concept HasSizeConcept = requires(T x) { x.size(); };

void demo6() {
    cout << "Demo6  HasSize<vector<int>> = " << HasSize<vector<int>>::value << '\n';  // 1
    cout << "Demo6  HasSize<string>      = " << HasSize<string>::value << '\n';       // 1
    cout << "Demo6  HasSize<int>         = " << HasSize<int>::value << '\n';          // 0

    // Same questions, same answers, with the C++20 concept.
    cout << "Demo6  HasSizeConcept<vector<int>> = " << HasSizeConcept<vector<int>> << '\n';  // 1
    cout << "Demo6  HasSizeConcept<string>      = " << HasSizeConcept<string> << '\n';       // 1
    cout << "Demo6  HasSizeConcept<int>         = " << HasSizeConcept<int> << '\n';          // 0
}

int main() {
    demo1();
    demo2();
    demo3();
    demo4();
    demo5();
    demo6();

    return 0;
}
