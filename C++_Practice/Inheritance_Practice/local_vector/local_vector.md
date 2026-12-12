# creating a vector class in C++

- Here we are making the vector in C++. There are important aspects to this that make it different in how it 
  works from an array in JavaScript.

- However, first, let's go into why we have to include the entirety of the class in a single .hpp file
  instead of having the class and function definitions in the .h (header) file and the function bodies 
  in a corresponding .cpp file.

- C++ typiclly splits code into header files (.h) for declarations and source files (.cpp) for definitions
  , though template classes are the exception to this rule. As a reminder, a template class is one that relies
  on a dynamic type (T) that can change depending on what it is needed. Obviously for vectors, they can have 
  different data types such as a string (std::vector<std::string>) or integers (std::vector<int>). However, for the
  actual code in the vector class itself, it needs to be able to handle different types depending on what you need,
  which means the class needs a template cap (template<typename T>) at the top of the class to be able to handle 
  these different types.

# Why C++ Normally Splits Files (.h vs .cpp)

- Unlike JavaScript, which is interpreted or compiled on the fly, C++ compiles each .cpp file completely independently
  into machine code before linking them together. Splitting files solves three problems:

  - Faster Compilation: If you change how a function works inside math.cpp, the compiler only recompiles math.cpp. 
    If everything were in one massive file, changing one line of logic would force the entire project to recompile
    from scratch.

  - Preventing "Multiple Definition" Errors: If you include a file with function bodies in two different .cpp files,
    the compiler builds two identical copies of those functions. When the linker combines your program, it crashes
    because it doesn't know which copy to use. Headers avoid this by acting as a "table of contents" 
    (declarations only), while the .cpp file holdes the actual code once.

 - Hiding Implementation Details: Library authors can distribute compiled binaries alongside clean .h files so you
   can see what functions exist without seeing how they were written.

# Why Your vector<T> Must Stay in One File

  - Because your vector uses template <typename T>, it is not actual C++ code yet - it is a blueprint.

  - The compiler cannot generate machine code for push_back until someone actually writes vector<int> or 
    vector<std::string> in their code. If you hide the function bodies inside a vector.cpp file, another using
    vector<int> won't be able to see the blueprint to build the int version, resulting in a linker error 
    (undefined reference).

  - For templates, standard C++ convention is to put both the class declaration and all function bodies inside
    a single .hpp (or .h) file.


# Discussing Actual Prioties On Creating Functions Like pop_back()

   - While creating the functions for a homemade array in JavaScript, pop() involves actually deleting the 
     last element in the array. However, for the sake of raw speed in C++, we actually only decrease the size of
     the array, which is simply a class property that increments or decrements when we tell it to. So when pop_back()
     is called, we simply decrement the size of the vector so the element essentially won't be included in any loops
     or iterations. However, we'll still be able to access directly if we want.

    - In this simple new T[] version, the element physically stays in memory, and we just ignore it until it gets
      overwritten.

    - Because new T[capacity] allocates a fixed block of contructed T objects up front, you cannot individually delete
      a single slot out of the middle or end of a new[] array. Decrementing current_size effectively moves the "wall"
      of what the vector considers active data.

    * What Happens Step-By-Step

        - Imagine a vector<int> with a capacity of 4 and current_size of 3

        1. Before pop_back():

           - Memory looks like: [10, 20, 30, (unused)]

           - current_size is 3. Your class only allows access to indices 0, 1, and 2.

        2. During pop_back():

          - --current_size; runs.

          - memory still looks like: [ 10, 20, 30, (unused) ]

          - current_size is now 2. Because 30 sits at index 2, it is now past the current_size
            boundary and treated as garbage/unused space.

        3. Next push_back(99):

          - data[current_size++] = 99; writes directly into index 2.

          - Memory becomes: Memory becomes: [ 10, 20, 99, (unused) ].

    - The Catch with Complex Objects (Like std::string)

      - For simple types like int or double, leaving 30 sitting in memory is completely harmless and fast.

      - However, if you have vector<std::string> holding a massive 10MB string, simply decrementing current_size
        means that 10MB string stays alive in memory until either that slot is overwritten or the entire
        vector is destroyed.

      - In a production-grade std::vector (which uses uninitialized raw bytes instead of new T[]), pop_back()
        explicitly calls the element's destructor (data[current_size].~T()) to immediately destroy the object
        and free its internal resources without freeing the vector's vector's underlying array slot.

    - How C++ Solves This: operator[] vs. .at()

      - Because C++ assumes you want maximum performance by default, standard containers provide two different
        ways to access elements by index:

      - operator[] (Fast, Unchecked): Directly returns data[index]. If you pass an index greater than or equal
        to current_size, C++ allows it. Reading a popped element returns the stale value; reading past 
        current_capacity causes undefined behavior (reading random memory or crashing).

      - .at(index) (Safe, Bounds-Checked): Checks if index >= current_size first. If it is out of bounds, it
        throws an std::out_of_range exception instead of letting you read popped or invalid data.

# What is size_t?

   - size_t is an unsigned integer type designed specifically to represent the size of any object in 
     memory and to index arrays.

   - Unlike JavaScript, which uses a single number type for almost everything, C++ has specific types 
     tailored to hardware architecture.

   - Why use size_t instead of int?

     - It cannot be negative (unsigned): Array inidices, sizes, and capacities can never be less than 0.
       Because size_t is unsigned, it doesn't waste half of its number range on negative numbers.

     - It scales with your system: A standard int us usually 32 bits, which maxes out around 2.1 billion.
       On a modern 64-bit computer, size_t is automatically 64 bits, allowing your vector to hold trillions
       of elements if you have enough RAM.

    # One Trap to Watch Out For

    - Because size_t is unsigned, subtracting below 0 causes integer underflow - it wraps around to a massive
        positive number (e.g., 18,446,744,073,709,551,615 on 64-bit systems).

    - For example. looping backwards with size_t will cause an infinite loop:

        // BUG: When i is 0, --i wraps around to a huge positive number, so i >=0 is always true 
        for (size_t i = vec.size() - 1; i>= 0; --i) { ... }

    - In pop_back(), we wrote if (current_size > 0) specifically to prevent current_size from 
        underflowing past zero.

# Is the idea of this being a template class based being type dependent?

  - Yes, that is the exact reason. Because C++ is statically typed and deals directly with raw memory layouts,
    the compiler must know the exact byte size and behavior of the elements of the elements before it can 
    allocate memory or copy them.

  - In JavaScript, an array is actually a list of pointers to separate objects scattered across memory, so a 
    single JS array can effortlessly hold [42, "hello", true].

  - In C++, a vector stores its elements directly next to each other in one continuous block of memory:

    - An int takes up 4 bytes. Moving to the next element (data[i]) means jumping forward 4 bytes in memory.

    - A std::string takes up 24 or 32 bytes (depending on the compiler) and requires running custom code to 
      copy its characters when resized.

    - Because the memory math and copying rules are completely different for an int versus a std::string, a 
      single C++ vector cannot hold mixed types, and it cannot be compiled without knowing T is.

    - How template <typename T> solves this

    - Instead of forcing you to copy-paste and write IntVector, StringVector, and DoubleVector manually,
      template <typename T> turns your class into a code generator.

    - When you write:

      vector<int> numbers;
      vector<std::string> words;

    - Behind the scenes during compilation, C++ literally stamps out two completely separate classes in 
      machine code - one where every T is replaced with int (doing 4-byte memory jumps), and another where
      every T is replaced with std::string (doing 32-byte jumps and calling string copy constructors).
