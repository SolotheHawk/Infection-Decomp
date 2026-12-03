// LabelSymbols.java -- Ghidra script: label an overlay image (a .PRG loaded as raw binary) from a symbol list,
// run before analysis. Arguments: a TSV file of "address<TAB>name<TAB>kind" rows, written by
// tools/scripts/decompile from config/functions.tsv and the ELF's symbol table, and the retail _gp value (hex).
//   func  the overlay's functions: disassembled and made functions
//   data  the overlay's data objects: labelled
//   ext   main's functions and objects, which overlay code calls and reads: labelled in an uninitialized
//         "main" block (0x100000-0x3fffff) that holds names only
// $gp is set to _gp over the whole program, so gp-relative loads resolve to their globals.
//@category Decomp

import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.SourceType;

import java.math.BigInteger;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.util.List;

public class LabelSymbols extends GhidraScript
{
    @Override
    public void run() throws Exception
    {
        String[] args = getScriptArgs();
        List<String> rows = Files.readAllLines( Paths.get( args[0] ) );
        Memory mem = currentProgram.getMemory();
        Address mainStart = toAddr( 0x100000L );
        int funcs = 0, labels = 0;

        if ( !mem.contains( mainStart ) )
        {
            mem.createUninitializedBlock( "main", mainStart, 0x300000L, false );
        }
        if ( args.length > 1 )
        {
            Register gp = currentProgram.getRegister( "gp" );
            currentProgram.getProgramContext().setValue( gp, mem.getMinAddress(), mem.getMaxAddress(),
                                                         new BigInteger( args[1], 16 ) );
        }
        for ( String row : rows )
        {
            String[] f = row.split( "\t" );
            if ( f.length < 3 )
            {
                continue;
            }
            Address a = toAddr( Long.parseLong( f[0], 16 ) );
            if ( !mem.contains( a ) )
            {
                continue;
            }
            currentProgram.getSymbolTable().createLabel( a, f[1], SourceType.IMPORTED );
            labels++;
            if ( f[2].equals( "func" ) )
            {
                new DisassembleCommand( a, null, true ).applyTo( currentProgram, monitor );
                if ( getFunctionAt( a ) == null && createFunction( a, f[1] ) != null )
                {
                    funcs++;
                }
            }
        }
        println( "LabelSymbols: " + labels + " labels, " + funcs + " functions" );
    }
}
