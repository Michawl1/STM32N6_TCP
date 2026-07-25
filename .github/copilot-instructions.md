# Copilot Instructions

## C/C++ Instructions

### Ordering

- All member variables must be declared in alphabetical order
  within their access specifier section.
- All functions/methods must be in alphabetical order, with two
  exceptions: the constructor always comes first, and `init()`
  always comes second.
- `#include` directives must be in alphabetical order by
  filename. Use `""` for project files and `<>` for external
  files. The two styles may be intermixed — sort by name
  regardless of quote style.

### Naming Conventions

| Element              | Convention                                  | Example                            |
| -------------------- | ------------------------------------------- | ---------------------------------- |
| Member variables     | `m_` prefix, camelCase                      | `m_isInitialized`, `m_bufferSize`  |
| Class names          | PascalCase                                  | `EventManager`, `DataProcessor`    |
| Interface classes    | `I` prefix, PascalCase                      | `IHandler`, `IProcessor`           |
| Methods              | camelCase                                   | `getStatus()`, `init()`            |
| Parameters           | `_` prefix, camelCase                       | `_manager`, `_configFile`          |
| Local variables      | camelCase                                   | `retVal`, `outputMode`             |
| Constants            | UPPER_SNAKE_CASE                            | `BUFFER_SIZE`, `MAX_CACHE_SIZE`    |
| Enum type names      | PascalCase                                  | `CommandIds`, `StatusStates`       |
| Enum values          | UPPER_SNAKE_CASE                            | `INIT`, `PROCESS`, `COMPLETE`      |
| Namespaces           | camelCase                                   | `dataManager`, `eventProcessor`    |
| Free functions (C)   | snake_case                                  | `application_init()`               |

### Code Style

- Use 4-space indentation. No tabs.
- Allman brace style: opening brace on its own line for
  functions, control flow, namespaces, and classes.
- No space between control keywords and parentheses:
  `if(...)`, `for(...)`, `switch(...)`.
- Use `#pragma once` for include guards.
- Use explicit `void` for parameterless functions:
  `void init(void);`.
- Place each parameter on its own line in function signatures.
- Use `namespace NS = ns::...` aliases in `.cpp` files.
  Never use `using namespace`.
- Close namespace braces with a trailing comment:
  `} // namespace myNamespace`.
- Use C++03-style nested namespace declarations, not C++17
  `namespace a::b::c`.
- Root namespace is `ns`.
- Prefer `const` for file-scope constants over `constexpr`
  or `#define`.
- Use strongly typed enums: `enum CommandIds : uint8_t`.
- Each function/method must have exactly one return point,
  located at the end of the function/method body. Use a
  local variable (e.g., `retVal`) to accumulate the result.

### Class Layout

- Access specifier order: `private` first (member variables
  only), then `public`, then a second `private` section for
  private methods.
- Two-phase initialization: constructor sets members to
  zero/nullptr, `init()` performs actual setup.
- Use `assert` for precondition checks at the top of
  methods and postcondition checks at the bottom of `init()`.
- Use `override` on virtual method overrides.
- Interface destructors should be `protected` and defaulted.
- Method definitions in `.cpp` files must appear in the same
  order as their declarations in the corresponding `.hpp` file.

### Unit Tests

- Do not add section or grouping comments (e.g.,
  `// methodName tests`) inside unit test files. Test method
  names should be self-documenting.

### Comments

- The max line width for block comments and Doxygen comments
  must be 80 characters. Write line-efficiently: fill each
  line as close to 80 characters as possible before wrapping.
  Do not wrap mid-sentence unless the line would exceed 80
  characters.
- Do not use line comments for obvious code. Only add line
  comments when the code performs operations that would be
  difficult to infer from reading the code itself.
- All Doxygen comments for functions/methods must include the
  following tags in this order. Include all tags even if the
  description is left blank, except for `@param` which is
  only included when the function has parameters. `@pre` and
  `@post` must always be included; if there are no conditions,
  leave the tag blank.

```
@brief
@pre
@post
@param[in]  (only if there are input parameters)
@param[out] (only if there are output parameters)
@return
@details
```

- Each tag may only appear once. When a tag has multiple
  conditions (e.g., multiple `@pre` or `@post` conditions),
  each condition is placed on its own line, aligned with the
  text of the tag. For example:
  ```
   * @pre First condition.
   *      Second condition.
   * @post First result.
   *       Second result.
  ```
- Every `@pre` condition must have a corresponding
  `assert` at the top of the function/method body.
  Every `@post` condition must have a corresponding
  `assert` at the bottom of the function/method body.
  Do not list a condition in `@pre` or `@post` unless it
  is enforced by an assertion in the code.
- For void functions, use: "This function/method performs an
  operation and does not return a value."
- File headers use the following box format:

```cpp
/*
 *******************************************************************************
 * @file FileName.hpp
 * @date DD Month YYYY
 * @author
 *
 * @brief
 * @details
 *
 * @copyright (C) Company YYYY
 *******************************************************************************
 */
```

## FakeIt Instructions

### Stubbing

- Never use `AlwaysReturn()`. Always specify an explicit
  return sequence using `.Return()` with a quantity:
  ```cpp
  When(Method(mock, foo))
    .Return(1_Times(true));
  ```
- For multiple sequential returns of different values, chain
  `.Return()` calls rather than using comma-separated values:
  ```cpp
  When(Method(mock, foo))
    .Return(1_Times(false))
    .Return(1_Times(true));
  ```
- When the same value is returned multiple times
  consecutively, use a single `.Return()` with the
  appropriate count instead of chaining identical calls:
  ```cpp
  // Good:
  When(Method(mock, foo))
    .Return(3_Times(true));
  // Bad:
  When(Method(mock, foo))
    .Return(1_Times(true))
    .Return(1_Times(true))
    .Return(1_Times(true));
  ```

### Verification

- Do not set expectations or verifications in `init()` methods.
  `When(Method(...))` and `Verify(Method(...))` must be placed
  in test bodies, not in initialization routines.
- Every call expectation set with `When(Method(...))` must have a
  corresponding `Verify(Method(...))` assertion in the test.
- Never use bare `.Times()` without a quantity type. Always
  use the `_Times` literal suffix for explicit counts:
  ```cpp
  Verify(Method(mock, foo))
    .Exactly(1_Times);
  ```
- Prefer `Exactly(n_Times)` over `AtLeast`, `AtMost`, or
  `Never` when the exact call count is known.

## Python Instructions

### File Headers

- All Python files must begin with a module-level docstring
  using the following format:

```python
"""
Brief description of the file's purpose.

:file: filename.py
:date: DD Month YYYY
:author: First Last (email@domain.com)
"""
```

### Naming Conventions

| Element              | Convention                                  | Example                                  |
| -------------------- | ------------------------------------------- | ---------------------------------------- |
| Classes              | PascalCase                                  | `DataValidator`, `FileManager`           |
| Interface classes    | `I` prefix, PascalCase                      | `ITransfer`                              |
| Methods              | snake_case                                  | `read_metadata()`, `delete_data()`       |
| Parameters           | `_` prefix, snake_case                      | `_config_file_path`, `_data_buffer`      |
| Local variables      | snake_case                                  | `ret_val`, `byte1`                       |
| Module-level consts  | UPPER_SNAKE_CASE                            | `BUFFER_SIZE`, `PING`                    |
| Module filenames     | snake_case                                  | `file_manager.py`, `data_processor.py`   |
| Private members      | `_` prefix, snake_case                      | `self._handler`, `self._config_file`     |
| Dictionary keys      | snake_case (strings)                        | `"cmd"`, `"status"`, `"build_number"`    |

### Code Style

- Use 4-space indentation. No tabs.
- Place each parameter on its own line in function/method
  signatures, indented by 8 spaces from the `def` keyword.
- Use `self` on its own line in method signatures:
  ```python
  def close(
          self
  ) -> None:
  ```
- All functions and methods must include a return type
  annotation, including `-> None` for void functions.
- All parameters must include type annotations.
- Use `import module.submodule` style imports; access symbols
  via their fully qualified name. Only use `as` aliases for
  utility modules (e.g.,
  `import utils.config as config`).
  Never use `from module import *`.
- `import` statements must be in alphabetical order.
- Use context managers (`with` statement) for resources
  that implement `__enter__`/`__exit__`.
- Use `ret_val` as the standard return variable name.
- Each function/method must have exactly one return point,
  located at the end of the function/method body. Use
  `ret_val` to accumulate the result and return it at the
  end.
- Dictionary keys must be declared in alphabetical order
  within their nesting level.

### Class Layout

- Classes that manage resources must implement context
  manager protocol: `__enter__` and `__exit__`.
- Constructor (`__init__`) comes first, then `__enter__`,
  `__exit__`, then remaining methods in alphabetical order.
  The `_` prefix is treated as part of the name for sorting,
  so dunder methods (`__`) sort before private methods (`_`),
  which sort before public methods.
- All methods must be in alphabetical order, with the
  exception that `__init__` always comes first.
- Abstract base classes use `abc.ABC` and `@abc.abstractmethod`.

### Docstrings

- All classes must have a class-level docstring.
- Do not use line comments for obvious code. Only add line
  comments when the code performs operations that would be
  difficult to infer from reading the code itself.
- All methods must have a docstring with the following
  structure:
  ```
  Brief description.
  :param _name: Description.
  :return: Description.
  :raises ExceptionType: Description.
  ```
- `:param` tags are only included when there are parameters
  (excluding `self`).
- `:return:` is included on all methods, using "None" for
  void methods.
- `:raises` is only included when the method raises
  exceptions.

### Script Files

- Script files (entry points) must guard execution with
  `if __name__ == "__main__":`.
- Use `argparse` for command-line argument parsing when
  the script accepts arguments.
- Print status messages to stdout using `print()` with
  descriptive messages (e.g., `"Pinging device..."`,
  `"Ping success"`, `"Ping failed"`).