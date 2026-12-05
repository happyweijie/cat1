# cat (1)

Improved `cat` command which prints each file name and contents of directories/subdirectories.

```console
~/$ cc main.c

~/$ ./a.out hello.py hello.cpp
=================================== hello.py ===================================
print("hello")

================================== hello.cpp ===================================
import std;

int main() {
    std::println("hello, world");
}

~/$ ./a.out test_data # print directories/subdirectories
================================ test_data/1.in ================================
1 2 3 4

============================== test_data/hello.py ==============================
print("hello")

=============================== test_data/2.out ================================
foo bar baz

============================= test_data/abc/hi.txt =============================
hi everyone!
```