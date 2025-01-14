

# Start pyc-objdump output

.set version_pyvm	 62211
.set flags		 0x00000040
.set filename		 "test-data/lex/python/totor_3.py"
.set name		 "<module>"
.set stack_size		 3
.set arg_count		 0

.interned
	"factorial"
	"n"
	"fibonacci"
	"append"
	"fib_seq"
	"False"
	"range"
	"int"
	"True"
	"i"
	"is_prime"
	"__main__"
	"Yes"
	"No"
	"__name__"
	"format"
	"<module>"

.consts
.code_start 1
.set version_pyvm	 62211
.set flags		 0x00000043
.set filename		 "test-data/lex/python/totor_3.py"
.set name		 "factorial"
.set stack_size		 4
.set arg_count		 1

.consts
	None
	0
	1

.names
	"factorial"

.varnames
	"n"

.text
.line 2
	LOAD_FAST             0	# "n"
	LOAD_CONST            1	# 0
	COMPARE_OP            2	# "=="
	POP_JUMP_IF_FALSE     label_0
.line 3
	LOAD_CONST            2	# 1
	RETURN_VALUE          
.line 5
label_0:
	LOAD_FAST             0	# "n"
	LOAD_GLOBAL           0
	LOAD_FAST             0	# "n"
	LOAD_CONST            2	# 1
	BINARY_SUBTRACT       
	CALL_FUNCTION         1
	BINARY_MULTIPLY       
	RETURN_VALUE          
	LOAD_CONST            0	# None
	RETURN_VALUE          
.code_end
.code_start 7
.set version_pyvm	 62211
.set flags		 0x00000043
.set filename		 "test-data/lex/python/totor_3.py"
.set name		 "fibonacci"
.set stack_size		 4
.set arg_count		 1

.consts
	None
	0
	1
	2
	-1
	-2

.names
	"fibonacci"
	"append"

.varnames
	"n"
	"fib_seq"

.text
.line 8
	LOAD_FAST             0	# "n"
	LOAD_CONST            1	# 0
	COMPARE_OP            1	# "<="
	POP_JUMP_IF_FALSE     label_0
.line 9
	BUILD_LIST            0
	RETURN_VALUE          
.line 10
label_0:
	LOAD_FAST             0	# "n"
	LOAD_CONST            2	# 1
	COMPARE_OP            2	# "=="
	POP_JUMP_IF_FALSE     label_1
.line 11
	LOAD_CONST            1	# 0
	BUILD_LIST            1
	RETURN_VALUE          
.line 12
label_1:
	LOAD_FAST             0	# "n"
	LOAD_CONST            3	# 2
	COMPARE_OP            2	# "=="
	POP_JUMP_IF_FALSE     label_2
.line 13
	LOAD_CONST            1	# 0
	LOAD_CONST            2	# 1
	BUILD_LIST            2
	RETURN_VALUE          
.line 15
label_2:
	LOAD_GLOBAL           0
	LOAD_FAST             0	# "n"
	LOAD_CONST            2	# 1
	BINARY_SUBTRACT       
	CALL_FUNCTION         1
	STORE_FAST            1	# "fib_seq"
.line 16
	LOAD_FAST             1	# "fib_seq"
	LOAD_ATTR             1
	LOAD_FAST             1	# "fib_seq"
	LOAD_CONST            4	# -1
	BINARY_SUBSCR         
	LOAD_FAST             1	# "fib_seq"
	LOAD_CONST            5	# -2
	BINARY_SUBSCR         
	BINARY_ADD            
	CALL_FUNCTION         1
	POP_TOP               
.line 17
	LOAD_FAST             1	# "fib_seq"
	RETURN_VALUE          
	LOAD_CONST            0	# None
	RETURN_VALUE          
.code_end
.code_start 19
.set version_pyvm	 62211
.set flags		 0x00000043
.set filename		 "test-data/lex/python/totor_3.py"
.set name		 "is_prime"
.set stack_size		 5
.set arg_count		 1

.consts
	None
	1
	2
	0.500000
	0

.names
	"False"
	"range"
	"int"
	"True"

.varnames
	"n"
	"i"

.text
.line 20
	LOAD_FAST             0	# "n"
	LOAD_CONST            1	# 1
	COMPARE_OP            1	# "<="
	POP_JUMP_IF_FALSE     label_0
.line 21
	LOAD_GLOBAL           0
	RETURN_VALUE          
.line 22
label_0:
	SETUP_LOOP            label_3
	LOAD_GLOBAL           1
	LOAD_CONST            2	# 2
	LOAD_GLOBAL           2
	LOAD_FAST             0	# "n"
	LOAD_CONST            3	# 0.500000
	BINARY_POWER          
	CALL_FUNCTION         1
	LOAD_CONST            1	# 1
	BINARY_ADD            
	CALL_FUNCTION         2
	GET_ITER              
label_1:
	FOR_ITER              label_2
	STORE_FAST            1	# "i"
.line 23
	LOAD_FAST             0	# "n"
	LOAD_FAST             1	# "i"
	BINARY_MODULO         
	LOAD_CONST            4	# 0
	COMPARE_OP            2	# "=="
	POP_JUMP_IF_FALSE     label_1
.line 24
	LOAD_GLOBAL           0
	RETURN_VALUE          
	JUMP_ABSOLUTE         label_1
label_2:
	POP_BLOCK             
.line 25
label_3:
	LOAD_GLOBAL           3
	RETURN_VALUE          
.code_end
	"__main__"
	"Factorial of 5: {}"
	5
	"First 10 Fibonacci numbers: {}"
	10
	"Is 29 a prime number? {}"
	29
	"Yes"
	"No"
	None

.names
	"factorial"
	"fibonacci"
	"is_prime"
	"__name__"
	"format"

.text
.line 1
	LOAD_CONST            0	# <code:"factorial">
	MAKE_FUNCTION         0
	STORE_NAME            0	# "factorial"
.line 7
	LOAD_CONST            1	# <code:"fibonacci">
	MAKE_FUNCTION         0
	STORE_NAME            1	# "fibonacci"
.line 19
	LOAD_CONST            2	# <code:"is_prime">
	MAKE_FUNCTION         0
	STORE_NAME            2	# "is_prime"
.line 27
	LOAD_NAME             3	# "__name__"
	LOAD_CONST            3	# "__main__"
	COMPARE_OP            2	# "=="
	POP_JUMP_IF_FALSE     label_2
.line 28
	LOAD_CONST            4	# "Factorial of 5: {}"
	LOAD_ATTR             4
	LOAD_NAME             0	# "factorial"
	LOAD_CONST            5	# 5
	CALL_FUNCTION         1
	CALL_FUNCTION         1
	PRINT_ITEM            
	PRINT_NEWLINE         
.line 29
	LOAD_CONST            6	# "First 10 Fibonacci numbers: {}"
	LOAD_ATTR             4
	LOAD_NAME             1	# "fibonacci"
	LOAD_CONST            7	# 10
	CALL_FUNCTION         1
	CALL_FUNCTION         1
	PRINT_ITEM            
	PRINT_NEWLINE         
.line 30
	LOAD_CONST            8	# "Is 29 a prime number? {}"
	LOAD_ATTR             4
	LOAD_NAME             2	# "is_prime"
	LOAD_CONST            9	# 29
	CALL_FUNCTION         1
	POP_JUMP_IF_FALSE     label_0
	LOAD_CONST            10	# "Yes"
	JUMP_FORWARD          label_1
label_0:
	LOAD_CONST            11	# "No"
label_1:
	CALL_FUNCTION         1
	PRINT_ITEM            
	PRINT_NEWLINE         
	JUMP_FORWARD          label_2
label_2:
	LOAD_CONST            12	# None
	RETURN_VALUE          

# Disassembled Tue Jan 14 11:31:29 2025
