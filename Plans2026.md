Just to not forget

## Code Style
Refactoring old and new modules

- all header and file names -> snake_case.cpp snake_case.hpp
- .hpp for headers instead of .h
- public: private: protected: in classes indent 0 
- C++ casts (static_cast) instead of C style cast ((int)x, (float)y). mb I'll make smth like to_f32() to_i32() in future
- prefer Composition over Inheritance 
- try to avoid virtual func calls in every frame update
