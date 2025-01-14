

# Start pyc-objdump output

.set version_pyvm	 62211
.set flags		 0x00000040
.set filename		 "test-data/lex/python/totor_2.py"
.set name		 "<module>"
.set stack_size		 3
.set arg_count		 0

.interned
	"a"
	"b"
	"add"
	"subtract"
	"multiply"
	"ValueError"
	"divide"
	"add_result"
	"subtract_result"
	"multiply_result"
	"divide_result"
	"<module>"

.consts
.code_start 1
.set version_pyvm	 62211
.set flags		 0x00000043
.set filename		 "test-data/lex/python/totor_2.py"
.set name		 "add"
.set stack_size		 2
.set arg_count		 2

.consts
	None

.varnames
	"a"
	"b"

.text
.line 2
	LOAD_FAST             0	# "a"
	LOAD_FAST             1	# "b"
	BINARY_ADD            
	RETURN_VALUE          
.code_end
.code_start 4
.set version_pyvm	 62211
.set flags		 0x00000043
.set filename		 "test-data/lex/python/totor_2.py"
.set name		 "subtract"
.set stack_size		 2
.set arg_count		 2

.consts
	None

.varnames
	"a"
	"b"

.text
.line 5
	LOAD_FAST             0	# "a"
	LOAD_FAST             1	# "b"
	BINARY_SUBTRACT       
	RETURN_VALUE          
.code_end
.code_start 7
.set version_pyvm	 62211
.set flags		 0x00000043
.set filename		 "test-data/lex/python/totor_2.py"
.set name		 "multiply"
.set stack_size		 2
.set arg_count		 2

.consts
	None

.varnames
	"a"
	"b"

.text
.line 8
	LOAD_FAST             0	# "a"
	LOAD_FAST             1	# "b"
	BINARY_MULTIPLY       
	RETURN_VALUE          
.code_end
.code_start 10
.set version_pyvm	 62211
.set flags		 0x00000043
.set filename		 "test-data/lex/python/totor_2.py"
.set name		 "divide"
.set stack_size		 2
.set arg_count		 2

.consts
	None
	0
	"Cannot divide by zero!"

.names
	"ValueError"

.varnames
	"a"
	"b"

.text
.line 11
	LOAD_FAST             1	# "b"
	LOAD_CONST            1	# 0
	COMPARE_OP            2	# "=="
	POP_JUMP_IF_FALSE     label_0
.line 12
	LOAD_GLOBAL           0
	LOAD_CONST            2	# "Cannot divide by zero!"
	CALL_FUNCTION         1
	RAISE_VARARGS         1
	JUMP_FORWARD          label_0
.line 13
label_0:
	LOAD_FAST             0	# "a"
	LOAD_FAST             1	# "b"
	BINARY_DIVIDE         
	RETURN_VALUE          
.code_end
	10
	5
	None

.names
	"add"
	"subtract"
	"multiply"
	"divide"
	"a"
	"b"
	"add_result"
	"subtract_result"
	"multiply_result"
	"divide_result"

.text
.line 1
	LOAD_CONST            0	# <code:"add">
	MAKE_FUNCTION         0
	STORE_NAME            0	# "add"
.line 4
	LOAD_CONST            1	# <code:"subtract">
	MAKE_FUNCTION         0
	STORE_NAME            1	# "subtract"
.line 7
	LOAD_CONST            2	# <code:"multiply">
	MAKE_FUNCTION         0
	STORE_NAME            2	# "multiply"
.line 10
	LOAD_CONST            3	# <code:"divide">
	MAKE_FUNCTION         0
	STORE_NAME            3	# "divide"
.line 15
	LOAD_CONST            4	# 10
	STORE_NAME            4	# "a"
.line 16
	LOAD_CONST            5	# 5
	STORE_NAME            5	# "b"
.line 18
	LOAD_NAME             0	# "add"
	LOAD_NAME             4	# "a"
	LOAD_NAME             5	# "b"
	CALL_FUNCTION         2
	STORE_NAME            6	# "add_result"
.line 19
	LOAD_NAME             1	# "subtract"
	LOAD_NAME             4	# "a"
	LOAD_NAME             5	# "b"
	CALL_FUNCTION         2
	STORE_NAME            7	# "subtract_result"
.line 20
	LOAD_NAME             2	# "multiply"
	LOAD_NAME             4	# "a"
	LOAD_NAME             5	# "b"
	CALL_FUNCTION         2
	STORE_NAME            8	# "multiply_result"
.line 21
	LOAD_NAME             3	# "divide"
	LOAD_NAME             4	# "a"
	LOAD_NAME             5	# "b"
	CALL_FUNCTION         2
	STORE_NAME            9	# "divide_result"
.line 23
	LOAD_NAME             6	# "add_result"
	PRINT_ITEM            
	PRINT_NEWLINE         
.line 24
	LOAD_NAME             7	# "subtract_result"
	PRINT_ITEM            
	PRINT_NEWLINE         
.line 25
	LOAD_NAME             8	# "multiply_result"
	PRINT_ITEM            
	PRINT_NEWLINE         
.line 26
	LOAD_NAME             9	# "divide_result"
	PRINT_ITEM            
	PRINT_NEWLINE         
	LOAD_CONST            6	# None
	RETURN_VALUE          

# Disassembled Tue Jan 14 12:48:35 2025