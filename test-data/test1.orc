( [1:0:newline] 
 [2:0:comment] # Start pyc-objdump output [2:26:newline] 

 [4:0:dir::set] .set version_pyvm [4:17:blank] 	  [4:19:number::float] 62211
 [5:0:dir::set] .set flags [5:10:blank] 		  [5:13:number::float] 0x00000040 [5:23:newline] 
 [6:0:dir::set] .set filename [6:13:blank] 		  [6:16:string] "test-data/totor.py" [6:36:newline] 
 [7:0:dir::set] .set name [7:9:blank] 		  [7:12:string] "<module>" [7:22:newline] 
 [8:0:dir::set] .set stack_size [8:15:blank] 		  [8:18:number::float] 2
 [9:0:dir::set] .set arg_count [9:14:blank] 		  [9:17:number::float] 0
 [10:0:newline] 
 [11:0:dir::interned] .interned [11:9:newline] 
 [12:0:blank] 	 [12:1:string] "a" [12:4:newline] 
 [13:0:blank] 	 [13:1:string] "b" [13:4:newline] 
 [14:0:blank] 	 [14:1:string] "<module>" [14:11:newline] 

 [16:0:dir::consts] .consts [16:7:newline] 
 [17:0:blank] 	 [17:1:number::float] 2
 [18:0:blank] 	 [18:1:number::float] 4
 [19:0:blank] 	 [19:1:symbol] None [19:5:newline] 

 [21:0:dir::names] .names [21:6:newline] 
 [22:0:blank] 	 [22:1:string] "a" [22:4:newline] 
 [23:0:blank] 	 [23:1:string] "b" [23:4:newline] 

 [25:0:dir::text] .text [25:5:newline] 
 [26:0:dir::line] .line [26:5:blank]   [26:6:number::float] 1
 [27:0:blank] 	 [27:1:symbol] LOAD_CONST [27:11:blank]              [27:23:number::float] 0	 [27:25:comment] # 2 [27:28:newline] 
 [28:0:blank] 	 [28:1:symbol] STORE_NAME [28:11:blank]              [28:23:number::float] 0	 [28:25:comment] # "a" [28:30:newline] 
 [29:0:dir::line] .line [29:5:blank]   [29:6:number::float] 2
 [30:0:blank] 	 [30:1:symbol] LOAD_CONST [30:11:blank]              [30:23:number::float] 1	 [30:25:comment] # 4 [30:28:newline] 
 [31:0:blank] 	 [31:1:symbol] STORE_NAME [31:11:blank]              [31:23:number::float] 1	 [31:25:comment] # "b" [31:30:newline] 
 [32:0:dir::line] .line [32:5:blank]   [32:6:number::float] 3
 [33:0:blank] 	 [33:1:symbol] LOAD_NAME [33:10:blank]               [33:23:number::float] 0	 [33:25:comment] # "a" [33:30:newline] 
 [34:0:blank] 	 [34:1:symbol] LOAD_NAME [34:10:blank]               [34:23:number::float] 1	 [34:25:comment] # "b" [34:30:newline] 
 [35:0:blank] 	 [35:1:symbol] COMPARE_OP [35:11:blank]              [35:23:number::float] 0	 [35:25:comment] # "<" [35:30:newline] 
 [36:0:blank] 	 [36:1:symbol] POP_JUMP_IF_FALSE [36:18:blank]       [36:23:symbol] label_0 [36:30:newline] 
 [37:0:dir::line] .line [37:5:blank]   [37:6:number::float] 4: [37:8:newline] 
 [38:0:blank] 	 [38:1:symbol] LOAD_NAME [38:10:blank]               [38:23:number::float] 0	 [38:25:comment] # "a" [38:30:newline] 
 [39:0:blank] 	 [39:1:symbol] PRINT_ITEM [39:11:blank]              [39:23:newline] 
 [40:0:blank] 	 [40:1:symbol] PRINT_NEWLINE [40:14:blank]           [40:23:newline] 
 [41:0:blank] 	 [41:1:symbol] JUMP_FORWARD [41:13:blank]            [41:23:symbol] label_1 [41:30:newline] 
 [42:0:dir::line] .line [42:5:blank]   [42:6:number::float] 6
 [43:0:symbol] label_0 [43:7:colon] : [43:8:newline] 
 [44:0:blank] 	 [44:1:symbol] LOAD_NAME [44:10:blank]               [44:23:number::float] 1	 [44:25:comment] # "b" [44:30:newline] 
 [45:0:blank] 	 [45:1:symbol] PRINT_ITEM [45:11:blank]              [45:23:newline] 
 [46:0:blank] 	 [46:1:symbol] PRINT_NEWLINE [46:14:blank]           [46:23:newline] 
 [47:0:symbol] label_1 [47:7:colon] : [47:8:newline] 
 [48:0:blank] 	 [48:1:symbol] LOAD_CONST [48:11:blank]              [48:23:number::float] 2	 [48:25:comment] # None [48:31:newline] 
 [49:0:blank] 	 [49:1:symbol] RETURN_VALUE [49:13:blank]            [49:23:newline] 

 [51:0:comment] # Disassembled Sat Jan 11 13:20:21 2025 [51:39:newline] 

 )
