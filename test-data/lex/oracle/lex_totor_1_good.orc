( [1:0:newline] 

 [3:0:comment] # Start pyc-objdump output [3:26:newline] 

 [5:0:dir::set] .set version_pyvm [5:17:blank] 	  [5:19:number::float] 62211
 [6:0:dir::set] .set flags [6:10:blank] 		  [6:13:number::float] 0x00000040 [6:23:newline] 
 [7:0:dir::set] .set filename [7:13:blank] 		  [7:16:string] "test-data/totor.py" [7:36:newline] 
 [8:0:dir::set] .set name [8:9:blank] 		  [8:12:string] "<module>" [8:22:newline] 
 [9:0:dir::set] .set stack_size [9:15:blank] 		  [9:18:number::float] 2
 [10:0:dir::set] .set arg_count [10:14:blank] 		  [10:17:number::float] 0
 [11:0:newline] 
 [12:0:dir::interned] .interned [12:9:newline] 
 [13:0:blank] 	 [13:1:string] "a" [13:4:newline] 
 [14:0:blank] 	 [14:1:string] "b" [14:4:newline] 
 [15:0:blank] 	 [15:1:string] "<module>" [15:11:newline] 

 [17:0:dir::consts] .consts [17:7:newline] 
 [18:0:blank] 	 [18:1:number::float] 2
 [19:0:blank] 	 [19:1:number::float] 4
 [20:0:blank] 	 [20:1:symbol] None [20:5:newline] 

 [22:0:dir::names] .names [22:6:newline] 
 [23:0:blank] 	 [23:1:string] "a" [23:4:newline] 
 [24:0:blank] 	 [24:1:string] "b" [24:4:newline] 

 [26:0:dir::text] .text [26:5:newline] 
 [27:0:dir::line] .line [27:5:blank]   [27:6:number::float] 1
 [28:0:blank] 	 [28:1:symbol] LOAD_CONST [28:11:blank]              [28:23:number::float] 0	 [28:25:comment] # 2 [28:28:newline] 
 [29:0:blank] 	 [29:1:symbol] STORE_NAME [29:11:blank]              [29:23:number::float] 0	 [29:25:comment] # "a" [29:30:newline] 
 [30:0:dir::line] .line [30:5:blank]   [30:6:number::float] 2
 [31:0:blank] 	 [31:1:symbol] LOAD_CONST [31:11:blank]              [31:23:number::float] 1	 [31:25:comment] # 4 [31:28:newline] 
 [32:0:blank] 	 [32:1:symbol] STORE_NAME [32:11:blank]              [32:23:number::float] 1	 [32:25:comment] # "b" [32:30:newline] 
 [33:0:dir::line] .line [33:5:blank]   [33:6:number::float] 3
 [34:0:blank] 	 [34:1:symbol] LOAD_NAME [34:10:blank]               [34:23:number::float] 0	 [34:25:comment] # "a" [34:30:newline] 
 [35:0:blank] 	 [35:1:symbol] LOAD_NAME [35:10:blank]               [35:23:number::float] 1	 [35:25:comment] # "b" [35:30:newline] 
 [36:0:blank] 	 [36:1:symbol] COMPARE_OP [36:11:blank]              [36:23:number::float] 0	 [36:25:comment] # "<" [36:30:newline] 
 [37:0:blank] 	 [37:1:symbol] POP_JUMP_IF_FALSE [37:18:blank]       [37:23:symbol] label_0 [37:30:newline] 
 [38:0:dir::line] .line [38:5:blank]   [38:6:number::float] 4: [38:8:newline] 
 [39:0:blank] 	 [39:1:symbol] LOAD_NAME [39:10:blank]               [39:23:number::float] 0	 [39:25:comment] # "a" [39:30:newline] 
 [40:0:blank] 	 [40:1:symbol] PRINT_ITEM [40:11:blank]              [40:23:newline] 
 [41:0:blank] 	 [41:1:symbol] PRINT_NEWLINE [41:14:blank]           [41:23:newline] 
 [42:0:blank] 	 [42:1:symbol] JUMP_FORWARD [42:13:blank]            [42:23:symbol] label_1 [42:30:newline] 
 [43:0:dir::line] .line [43:5:blank]   [43:6:number::float] 6
 [44:0:symbol] label_0 [44:7:colon] : [44:8:newline] 
 [45:0:blank] 	 [45:1:symbol] LOAD_NAME [45:10:blank]               [45:23:number::float] 1	 [45:25:comment] # "b" [45:30:newline] 
 [46:0:blank] 	 [46:1:symbol] PRINT_ITEM [46:11:blank]              [46:23:newline] 
 [47:0:blank] 	 [47:1:symbol] PRINT_NEWLINE [47:14:blank]           [47:23:newline] 
 [48:0:symbol] label_1 [48:7:colon] : [48:8:newline] 
 [49:0:blank] 	 [49:1:symbol] LOAD_CONST [49:11:blank]              [49:23:number::float] 2	 [49:25:comment] # None [49:31:newline] 
 [50:0:blank] 	 [50:1:symbol] RETURN_VALUE [50:13:blank]            [50:23:newline] 

 [52:0:comment] # Disassembled Sat Jan 11 13:20:21 2025 [52:39:newline] 

 )
