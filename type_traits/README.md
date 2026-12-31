# Type Traits in C++

A hands-on note about what type traits are, how they work inside, and what they are used for. Every demo comes with its code, an explanation, and the real output.

## Table of contents

1. [What is a type trait?](#1-what-is-a-type-trait)
2. [Why do we need them?](#2-why-do-we-need-them)
3. [Basic theory](#3-basic-theory)
4. [Demo 1: ask questions about a type](#4-demo-1-ask-questions-about-a-type)
5. [Demo 2: write my own traits](#5-demo-2-write-my-own-traits)
6. [Demo 3: choose code by type](#6-demo-3-choose-code-by-type)
7. [Demo 4: restrict which types are accepted](#7-demo-4-restrict-which-types-are-accepted)
8. [Demo 5: pick a faster algorithm](#8-demo-5-pick-a-faster-algorithm)
9. [Demo 6: check for a member function](#9-demo-6-check-for-a-member-function)
10. [Cheat sheet](#10-cheat-sheet)
11. [Common mistakes](#11-common-mistakes)
12. [Build and run](#12-build-and-run)

---

## 1. What is a type trait?

A type trait is like a **function that runs at compile time, takes a type, and answers something about that type**.

| | Normal function | Type trait |
|---|---|---|
| Input | a value: `square(5)` | a type: `is_integral_v<int>` |
| Output | a value | a constant, or another type |
| Written with | `( )` | `< >` |
| Evaluated | usually at runtime | always at compile time |

There are two main kinds:

| Kind | Example | Result |
|---|---|---|
| **Ask** about a type | `is_integral_v<int>` | `true` |
| **Transform** a type | `remove_const_t<const int>` | the type `int` |

The standard library provides many of them in the header `<type_traits>` (since C++11).

## 2. Why do we need them?

In a template, `T` can be any type, and sometimes the code needs to know more about it. Traits make it possible to:

- **Choose code by type:** handle pointers one way and numbers another way (Demo 3).
- **Reject wrong types** with a clear error message (Demo 4).
- **Optimize:** use a faster algorithm when the type allows it (Demo 5).

They cost nothing at runtime, because the compiler has already computed the answer.

## 3. Basic theory

Read this section first. All the demos are built from these pieces.

### 3.1 Compile time and runtime

- **Compile time:** when `g++` turns the source code into a program.
- **Runtime:** when the program runs.

The compiler knows that `5` is `5` and that `x` is an `int`. It does not know what the user will type into `cin`. Traits only work with things the compiler knows, and it always knows the types.

### 3.2 Templates

```cpp
template <typename T>
T add(T a, T b) {
    return a + b;
}

add(1, 2);       // T = int
add(1.5, 2.5);   // T = double
```

`T` is a placeholder for a type. The compiler creates **one separate copy of the function for each `T`** that is used. Here it creates an `int` version and a `double` version.

A `struct` can be a template too. In that case the type is written inside `< >`, as in `vector<int>`.

### 3.3 Template specialization

Specialization means writing a **special version** of a template for some types.

```cpp
template <typename T>
struct Name {                                       // primary template: any type
    static constexpr const char* value = "something else";
};

template <>
struct Name<int> {                                  // specialization: only int
    static constexpr const char* value = "int";
};

Name<double>::value;   // "something else"
Name<int>::value;      // "int"
```

The compiler always picks the **most specific version that matches**.

How to recognize them: a specialization has an extra `< >` **after the name** (`struct Name<int>`). The primary template does not (`struct Name`).

### 3.4 `static constexpr` and `::`

```cpp
struct Box {
    static constexpr int value = 5;
};

cout << Box::value;   // 5, no Box object is created
```

- `static`: the member belongs to the struct itself, so no object is needed.
- `constexpr`: the value is known at compile time (see the [constexpr note](../constexpr/README.md)).
- `Box::value`: "the thing named `value` inside `Box`".

### 3.5 `using`: another name for a type

```cpp
using Number = int;
Number x = 5;        // same as: int x = 5;
```

It can also be placed inside a struct:

```cpp
struct Box {
    using type = int;
};

Box::type y = 5;     // same as: int y = 5;
```

This is how a trait "returns" a type. A struct has no `return`, so it stores the answer under the name `type`.

> **Note:** `using namespace std;` is a different use of the same keyword. It lets us write `cout` instead of `std::cout`.

### 3.6 `static_assert`

`static_assert` checks a condition **at compile time**.

```cpp
static_assert(sizeof(char) == 1);                     // true: nothing happens
static_assert(is_integral_v<double>, "not integer");  // false: does not compile
```

The second argument is an optional error message.

| | When it checks | If the condition is false |
|---|---|---|
| `if` | runtime | skips the branch |
| `assert` | runtime | stops the program |
| `static_assert` | compile time | the program is not compiled |

The condition must be known at compile time, so this is an error:

```cpp
int x;
cin >> x;
static_assert(x > 0);   // error: the compiler does not know x
```

### 3.7 The `_v` and `_t` shortcuts

| Long form | Short form | Gives |
|---|---|---|
| `is_integral<T>::value` | `is_integral_v<T>` | a `bool` (`_v` = value) |
| `remove_const<T>::type` | `remove_const_t<T>` | a type (`_t` = type) |

Both forms mean the same thing. The short form is easier to read.

---

## 4. Demo 1: ask questions about a type

**Goal:** use traits that already exist in the standard library.

### New syntax

| Syntax | Question |
|---|---|
| `is_integral_v<T>` | Is `T` an integer type (`int`, `long long`, `char`, `bool`, ...)? |
| `is_pointer_v<T>` | Is `T` a pointer? |
| `is_same_v<A, B>` | Are `A` and `B` exactly the same type? |

These are not functions, so there are no `( )`. The result is a `bool`, and `cout` prints it as `1` (true) or `0` (false).

### Code

```cpp
void demo1() {
    cout << "Demo1  is_integral<int>      = " << is_integral_v<int> << '\n';
    cout << "Demo1  is_integral<double>   = " << is_integral_v<double> << '\n';
    cout << "Demo1  is_pointer<int*>      = " << is_pointer_v<int*> << '\n';
    cout << "Demo1  is_same<int, int32_t> = " << is_same_v<int, int32_t> << '\n';
    cout << "Demo1  is_same<int, const int> = " << is_same_v<int, const int> << '\n';

    static_assert(is_integral_v<int>);
    // static_assert(is_integral_v<double>); // Compile error
}
```

Output:

```
Demo1  is_integral<int>      = 1
Demo1  is_integral<double>   = 0
Demo1  is_pointer<int*>      = 1
Demo1  is_same<int, int32_t> = 1
Demo1  is_same<int, const int> = 0
```

### Explanation

- `is_same<int, int32_t>` is `1` because `int32_t` is just another name for `int` on this compiler.
- `is_same<int, const int>` is `0` because adding `const` makes a **different type**.
- `static_assert(is_integral_v<int>)` prints nothing. It compiles, which proves that the answer is known at compile time.

Uncommenting the last line stops the build:

```
error: static assertion failed
```

---

## 5. Demo 2: write my own traits

**Goal:** see how a trait works inside by rewriting `is_pointer` and `remove_const`.

### New syntax

In section 3.3, the specialization was for one exact type (`Name<int>`). It can also be for a **pattern**:

| Specialization | Matches | Example |
|---|---|---|
| `struct X<T*>` | any pointer | `int*` matches, with `T = int` |
| `struct X<const T>` | any const type | `const int` matches, with `T = int` |

The compiler puts the pattern next to the real type to find `T`:

```
pattern:     const  T
real type:   const  int      ->  T = int
```

The `const` belongs to the **pattern**, so it is not part of `T`. This is the key to understanding `MyRemoveConst`.

`auto` as a return type (in `sumArray` below) means "let the compiler work out the return type from the `return` statement".

### Code

```cpp
// --- Trait 1: returns a bool ---
template <typename T>
struct MyIsPointer {                    // any T: no
    static constexpr bool value = false;
};

template <typename T>
struct MyIsPointer<T*> {                // looks like T*: yes
    static constexpr bool value = true;
};

// --- Trait 2: returns a type ---
template <typename T>
struct MyRemoveConst {                  // no const: return T itself
    using type = T;
};

template <typename T>
struct MyRemoveConst<const T> {         // looks like const T: return only T
    using type = T;
};

// --- Practical use of remove_const ---
template <typename T>
auto sumArray(T* arr, int n) {
    // T total = 0; // Compile error when T = const int
    remove_const_t<T> total = 0;
    for (int i = 0; i < n; i++) total += arr[i];
    return total;
}

void demo2() {
    cout << "Demo2  MyIsPointer<int>  = " << MyIsPointer<int>::value << '\n';
    cout << "Demo2  MyIsPointer<int*> = " << MyIsPointer<int*>::value << '\n';

    cout << "Demo2  MyRemoveConst<int> is int       = "
         << is_same_v<MyRemoveConst<int>::type, int> << '\n';
    cout << "Demo2  MyRemoveConst<const int> is int = "
         << is_same_v<MyRemoveConst<const int>::type, int> << '\n';

    MyRemoveConst<const int>::type x = 5;   // same as: int x = 5;
    x = 10;                                 // OK: x is not const
    cout << "Demo2  x = " << x << '\n';

    int a[3] = {1, 2, 3};
    const int b[3] = {4, 5, 6};
    cout << "Demo2  sumArray(a) = " << sumArray(a, 3) << '\n';
    cout << "Demo2  sumArray(b) = " << sumArray(b, 3) << '\n';
}
```

Output:

```
Demo2  MyIsPointer<int>  = 0
Demo2  MyIsPointer<int*> = 1
Demo2  MyRemoveConst<int> is int       = 1
Demo2  MyRemoveConst<const int> is int = 1
Demo2  x = 10
Demo2  sumArray(a) = 6
Demo2  sumArray(b) = 15
```

### Explanation

Which version does the compiler choose?

| Written | Version chosen | `T` | Result |
|---|---|---|---|
| `MyIsPointer<int>` | primary | `int` | `value = false` |
| `MyIsPointer<int*>` | `<T*>` | `int` | `value = true` |
| `MyRemoveConst<int>` | primary | `int` | `type = int` |
| `MyRemoveConst<const int>` | `<const T>` | `int` | `type = int` |

- A type cannot be printed with `cout`, so the demo compares it with `int` using `is_same_v`.
- `MyRemoveConst` does not remove `const` from an existing variable. It gives a **new type** that can be used to declare another variable.

**Why is `remove_const` useful?** Look at the two calls to `sumArray`:

| Call | `T` | `T total = 0;` becomes | `total += ...` |
|---|---|---|---|
| `sumArray(a, 3)` | `int` | `int total = 0;` | OK |
| `sumArray(b, 3)` | `const int` | `const int total = 0;` | compile error |

```
error: assignment of read-only variable 'total'
```

With `remove_const_t<T>`, `total` is a normal `int` in both cases. The array `b` itself stays `const`.

> **Note:** in real code, use the traits from `<type_traits>`. For example, `MyIsPointer<int* const>::value` is `0`, because a const pointer does not match the pattern `T*`. The standard `is_pointer_v<int* const>` correctly gives `1`.

---

## 6. Demo 3: choose code by type

**Goal:** write one function that behaves differently for pointers, numbers and strings.

### New syntax

**`if constexpr`** (C++17) is an `if` that is decided **by the compiler**, not by the running program.

| | `if` | `if constexpr` |
|---|---|---|
| Decided | at runtime | at compile time |
| Condition | anything | must be known at compile time |
| Branch not taken | still compiled | discarded (in a template) |

**`is_arithmetic_v<T>`** asks: is `T` a number (an integer or floating-point type)?

### Code

```cpp
template <typename T>
string describe(const T& x) {
    if constexpr (is_pointer_v<T>) {
        return "pointer to " + describe(*x);
    } else if constexpr (is_arithmetic_v<T>) {
        return "number " + to_string(x);
    } else {
        return "text " + string(x);
    }
}

void demo3() {
    int n = 42;
    string s = "hi";

    cout << "Demo3  " << describe(n) << '\n';     // T = int
    cout << "Demo3  " << describe(s) << '\n';     // T = string
    cout << "Demo3  " << describe(&n) << '\n';    // T = int*
}
```

Output:

```
Demo3  number 42
Demo3  text hi
Demo3  pointer to number 42
```

### Explanation

The compiler creates one `describe` for each `T` and keeps only the matching branch. For `T = int`, the function is effectively:

```cpp
string describe(const int& x) {
    return "number " + to_string(x);
}
```

**Why not a plain `if`?** A plain `if` keeps all three branches, and all of them must be valid for every `T`. For `T = int`, two of them are not, even though they would never run:

- `*x`: an `int` cannot be dereferenced.
- `string(x)`: a string cannot be built from an `int` like this.

```
error: invalid type argument of unary '*' (have 'int')
```

**How does `describe(&n)` work?** The function calls `describe` again with the value behind the pointer:

1. `&n` is a pointer, so `T = int*` and the first branch is used.
2. `*x` is `42`, so it calls `describe(42)`.
3. Now `T = int`, and the result is `"number 42"`.
4. The final result is `"pointer to number 42"`.

---

## 7. Demo 4: restrict which types are accepted

**Goal:** write a function that accepts only integers and gives a clear error for anything else.

### New syntax

Nothing new. This demo combines two pieces from section 3:

```cpp
static_assert(is_integral_v<T>, "isEven() needs an integer type");
//            the question      the message if the answer is no
```

`8LL` is the number 8 with type `long long`.

### Code

```cpp
template <typename T>
bool isEven(T x) {
    static_assert(is_integral_v<T>, "isEven() needs an integer type");
    return x % 2 == 0;
}

void demo4() {
    cout << "Demo4  isEven(10) = " << isEven(10) << '\n';     // T = int
    cout << "Demo4  isEven(7)  = " << isEven(7) << '\n';      // T = int
    cout << "Demo4  isEven(8LL) = " << isEven(8LL) << '\n';   // T = long long

    // isEven(2.5); // Compile error, T = double
}
```

Output:

```
Demo4  isEven(10) = 1
Demo4  isEven(7)  = 0
Demo4  isEven(8LL) = 1
```

### Explanation

`isEven(2.5)` would fail even without `static_assert`, because `%` does not work with `double`. The difference is the first error message:

| | Error message |
|---|---|
| With `static_assert` | `static assertion failed: isEven() needs an integer type` |
| Without it | `invalid operands of types 'double' and 'int' to binary 'operator%'` |

The first one tells the caller what they did wrong. The second one forces them to read the code inside the function.

`static_assert` matters even more when the wrong type **still compiles**. For example, `x / 2` gives `2` for `5` but `2.5` for `5.0`. If a function is meant only for integers, nothing else would warn about it.

---

## 8. Demo 5: pick a faster algorithm

**Goal:** copy an array with the fast `memcpy` when the type allows it, and one element at a time when it does not.

### New syntax

**`memcpy(destination, source, number_of_bytes)`** (from `<cstring>`) copies a block of raw bytes. It does not care what the bytes mean. The size of the whole array is `n * sizeof(T)`.

**`is_trivially_copyable_v<T>`** asks: can a `T` be copied by just copying its bytes, with no special code to run when it is copied, moved or destroyed?

| Type | Result | Why |
|---|---|---|
| `int`, `double`, `int*`, `int[3]` | `true` | basic types, pointers, and arrays of them |
| `struct Point { int x, y; }` | `true` | everything is generated by the compiler |
| copy constructor is `= default`, members are trivially copyable | `true` | still generated by the compiler |
| hand-written copy/move constructor or assignment | `false` | special code must run |
| hand-written destructor | `false` | special code must run |
| has a `virtual` function or virtual base class | `false` | the object is more than its plain data |
| `string`, `vector`, or a struct containing them | `false` | they have hand-written copy code |

### Code

```cpp
template <typename T>
string copyArray(const T* src, T* dst, size_t n) {
    if constexpr (is_trivially_copyable_v<T>) {
        memcpy(dst, src, n * sizeof(T));                    // whole block at once
        return "memcpy";
    } else {
        for (size_t i = 0; i < n; i++) dst[i] = src[i];     // operator= for each one
        return "one by one";
    }
}

void demo5() {
    int a[3] = {1, 2, 3};
    int b[3];
    cout << "Demo5  int    -> " << copyArray(a, b, 3) << '\n';
    cout << "Demo5  b = " << b[0] << ' ' << b[1] << ' ' << b[2] << '\n';

    string s[2] = {"hello", "world"};
    string t[2];
    cout << "Demo5  string -> " << copyArray(s, t, 2) << '\n';
    cout << "Demo5  t = " << t[0] << ' ' << t[1] << '\n';
}
```

Output:

```
Demo5  int    -> memcpy
Demo5  b = 1 2 3
Demo5  string -> one by one
Demo5  t = hello world
```

### Explanation

**Why not use `memcpy` for a `string`?** A `string` contains a pointer to its characters. Copying the raw bytes copies only the pointer:

```
s[0] ──┐
       ├──> "some long text..."
t[0] ──┘
```

Both strings would think they own the same memory, and both would try to free it. With `t[0] = s[0]`, `t[0]` gets its own memory.

**`true` does not mean "always safe".** It means that `memcpy` gives the same result as a normal copy. For example, `struct { int* p; }` is trivially copyable, but after a normal copy both objects still point to the same `int`.

**This trait cannot be written like the ones in Demo 2.** Only the compiler knows how a type is copied, so the library asks the compiler for the answer.

> **Note:** in real code, use `std::copy` from `<algorithm>`. The common standard libraries already do this kind of optimization inside.

---

## 9. Demo 6: check for a member function

**Goal:** write a trait that answers: does `T` have a `.size()` function?

This is the hardest demo. The idea is the same as in Demo 2: one version says "no" and one version says "yes". But "has a `.size()`" is not a pattern like `T*`. Instead, we **try to write `x.size()` and see whether it is valid**.

### New syntax

| Tool | Meaning | Example |
|---|---|---|
| `declval<T>()` | pretend to have an object of type `T`, without creating it | `declval<string>().size()` |
| `decltype(expr)` | the type of an expression, without running it | `decltype(1 + 2.5)` is `double` |
| `void_t<X>` | always `void`, as long as `X` is valid | `void_t<int>` is `void` |

`declval` can only be used where code is checked but never run, such as inside `decltype`.

**Putting them together**, from the inside out:

```
                 declval<T>()              pretend to have a T
                 declval<T>().size()       call size() on it
        decltype(declval<T>().size())      what type does that give?
 void_t<decltype(declval<T>().size())>     void if all of this is valid
```

| `T` | `.size()` | Whole expression |
|---|---|---|
| `string` | exists | `void` |
| `int` | does not exist | invalid |

**SFINAE** (Substitution Failure Is Not An Error): when the expression is invalid, the compiler does not report an error. It ignores that version and uses the other one.

**`typename = void`** is a second template parameter with a default value and no name. So `HasSize<int>` really means `HasSize<int, void>`.

**`concept`** (C++20) is a named yes/no question about a type. **`requires(T x) { x.size(); }`** means: "given an `x` of type `T`, is `x.size()` valid?" Nothing is created and `size()` is never called.

### Code

```cpp
// --- C++17 way: void_t ---
template <typename T, typename = void>
struct HasSize {                                            // default: no
    static constexpr bool value = false;
};

template <typename T>
struct HasSize<T, void_t<decltype(declval<T>().size())>> {  // x.size() is valid: yes
    static constexpr bool value = true;
};

// --- C++20 way: concept ---
template <typename T>
concept HasSizeConcept = requires(T x) { x.size(); };

void demo6() {
    cout << "Demo6  HasSize<vector<int>> = " << HasSize<vector<int>>::value << '\n';
    cout << "Demo6  HasSize<string>      = " << HasSize<string>::value << '\n';
    cout << "Demo6  HasSize<int>         = " << HasSize<int>::value << '\n';

    cout << "Demo6  HasSizeConcept<vector<int>> = " << HasSizeConcept<vector<int>> << '\n';
    cout << "Demo6  HasSizeConcept<string>      = " << HasSizeConcept<string> << '\n';
    cout << "Demo6  HasSizeConcept<int>         = " << HasSizeConcept<int> << '\n';
}
```

Output:

```
Demo6  HasSize<vector<int>> = 1
Demo6  HasSize<string>      = 1
Demo6  HasSize<int>         = 0
Demo6  HasSizeConcept<vector<int>> = 1
Demo6  HasSizeConcept<string>      = 1
Demo6  HasSizeConcept<int>         = 0
```

### Explanation

How the C++17 version is chosen:

| Written | Really means | The "yes" version becomes | Chosen |
|---|---|---|---|
| `HasSize<string>` | `HasSize<string, void>` | `HasSize<string, void>`: matches | yes, `true` |
| `HasSize<int>` | `HasSize<int, void>` | invalid, so it is ignored | default, `false` |

The two ways compared:

| | C++17 | C++20 |
|---|---|---|
| Pretend to have an object | `declval<T>()` | `T x` in `requires(T x)` |
| Check that the code is valid | `void_t<decltype(...)>` | `{ x.size(); }` |
| Say yes or no | two structs | the concept is already a `bool` |
| Read the result | `HasSize<T>::value` | `HasSizeConcept<T>` |

Prefer the concept if the project can use C++20. The `void_t` version is still worth understanding, because a lot of existing code uses it.

---

## 10. Cheat sheet

| Trait | Meaning |
|---|---|
| `is_integral_v<T>` | `T` is an integer type (including `char` and `bool`) |
| `is_floating_point_v<T>` | `T` is `float`, `double` or `long double` |
| `is_arithmetic_v<T>` | `T` is an integer or floating-point type |
| `is_pointer_v<T>` | `T` is a pointer |
| `is_same_v<A, B>` | `A` and `B` are exactly the same type |
| `is_trivially_copyable_v<T>` | `T` can be copied with `memcpy` |
| `remove_const_t<T>` | `T` without `const` |
| `remove_reference_t<T>` | `T` without `&` or `&&` |

| Tool | Use it to |
|---|---|
| `static_assert` | stop the build when a condition is false |
| `if constexpr` | keep only the branch that fits the type |
| specialization | write a different version for some types |
| `concept` | give a name to a requirement on a type (C++20) |

| Feature | Needs at least |
|---|---|
| `<type_traits>`, `static_assert`, `decltype`, `declval` | C++11 |
| `_t` shortcuts (`remove_const_t`) | C++14 |
| `_v` shortcuts, `if constexpr`, `void_t`, `static_assert` without a message | C++17 |
| `concept`, `requires` | C++20 |

## 11. Common mistakes

- **Using `if` instead of `if constexpr`.** Every branch must then compile for every `T` (see Demo 3).
- **Forgetting that `int`, `const int` and `int&` are different types.** `is_same_v<int, const int>` is `false`, and so is `is_integral_v<int&>`.
- **Writing `( )` instead of `< >`.** The input is a type, not a value: `is_integral_v<int>`, not `is_integral_v(5)`.
- **Declaring a template inside a function.** C++ does not allow it. Put the trait outside.
- **Confusing `::value` and `::type`.** `::value` is a constant, `::type` is a type.

## 12. Build and run

Demo 6 uses `concept`, so C++20 is required:

```bash
g++ -std=c++20 -Wall main.cpp -o main
./main
```

With `-std=c++17`, the build fails with an error such as `'concept' does not name a type`.
