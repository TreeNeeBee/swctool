# SWCTOOL

## Roadmap

- [x] project truct
- [x] code base code
- [x] code template
- [x] config struct
- [x] config parser
  - [x] common
  - [x] state
  - [x] signal
  - [x] swcConfig
  - [x] config parser
- [x] code generator
  - [x] util
  - [x] template
  - [X] main struct
  - [X] module
  - [X] state
  - [X] signal
- [X] cmd parser
  - [X] create
  - [X] generate
  - [ ] remove
  - [X] help
- [x] main loop
- [x] example
- [x] docker file
- [ ] debugmode
- [ ] unittest

How to use:
1. create default swc config
  ```./swctool create default.json```
2. modify swc config file
3. generate swc with config
  ```./swctool generate default.json```

use docker cmd instead
+ ```docker run swctool -v .:/root create default.json```
+ ```docker run swctool -v .:/root generate default.json```

swc struct
/doc
/src


## limit

for now, just support two action:

- set value(s)
- transfer

only support format
if ( condiftions ) {
  action
}

plan:

support format
if ( condition1 ) {
  action1
} else if ( condition2 ) {
  action2
} else if ( conditionN ) {
  actionN
} else {
  else_Action
}

support action:
set values(s)
transfer
if - else
loop
  while( index-- ) { action }
timeout
  system  if ( timeMS > timeout ) action
  user  enable timer  if ( timeMS >= timeout || timeS >= timeout || timeMin >= timeout ) action disable timer

frame
{
  set values(s)
  transfer
  if - else + frame
  loop
  timeout
  frame
}

## name rule

macro
  DEF           DEF_XXX                 used for value or const define
  DEF_INNER     DEF_INNER_XXX           define value only used for local file
  DEF_Signal    DEF_Signal_XXX_YYY      define signal( xxx ) value enum( yyy )
  DEF_Internal  DEF_Internal_XXX_YYY    define internal( xxx ) value enum( yyy )
  CHECK         CHECK_XXX
  DECLARE       DECLARE_XXX             used for operate,code replace or multiple expansion
  
Here are some general rules regarding unions that might occasionally come in handy but we give them only for the sake of completeness since we will be using unions only in the context of binary expression trees:

Like a struct, all members of a union are public by default.

1. A union can have a constructor to initialize any of its members. A union without a constructor can be initialized with another union of the same type, with an expression of the type of the first member of the union, or with an initializer (enclosed in braces) of the type of the first member of the union.
2. A union can have other member functions, such as a destructor, but no member of a union can be declared virtual.
3. None of a union's data members can be declared static.
A union can be assigned to another union of the same type, but unions cannot be compared.
4. A union cannot be used as a base class in inheritance.
Unions can have objects as data members only if the objects do not have a constructor, a destructor, or an overloaded assignment operator.
5. Anonymous unions have some additional restrictions:
   - They can contain only data members.
   - All members must be public.
   - If declared at file scope (globally), an anonymous union must be explicitly declared static.
