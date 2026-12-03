// Decompile.java -- Ghidra script: print the decompiled C of the functions at the given addresses (hex), each
// between "==== address name" and "==== end" lines. Run by tools/scripts/decompile.
//@category Decomp

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;

public class Decompile extends GhidraScript
{
    @Override
    public void run() throws Exception
    {
        DecompInterface di = new DecompInterface();
        di.openProgram( currentProgram );
        for ( String arg : getScriptArgs() )
        {
            Function fn = getFunctionAt( toAddr( Long.parseLong( arg, 16 ) ) );
            System.out.println( "==== " + arg + " " + ( fn != null ? fn.getName() : "(no function)" ) );
            if ( fn != null )
            {
                DecompileResults r = di.decompileFunction( fn, 120, monitor );
                System.out.println( r.decompileCompleted() ? r.getDecompiledFunction().getC()
                                                           : "decompile failed: " + r.getErrorMessage() );
            }
            System.out.println( "==== end" );
        }
        di.dispose();
    }
}
