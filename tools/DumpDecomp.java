import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Program;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;

public class DumpDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        Program prog = getCurrentProgram();
        String outPath = System.getenv("DECOMP_OUT");
        if (outPath == null) outPath = "decomp.c";
        DecompInterface di = new DecompInterface();
        di.toggleCCode(true);
        di.toggleSyntaxTree(true);
        di.setSimplificationStyle("decompile");
        di.openProgram(prog);
        FunctionManager fm = prog.getFunctionManager();
        int total = 0, ok = 0;
        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(new File(outPath))));
        pw.println("// program: " + prog.getName() + " imagebase=" + prog.getImageBase());
        for (Function f : fm.getFunctions(true)) {
            if (f.isExternal() || f.isThunk()) continue;
            total++;
            if (total % 250 == 0) println("decompiled " + total);
            DecompileResults res = di.decompileFunction(f, 30, monitor);
            String name = f.getName();
            pw.println("\n/* ===== " + name + " @ " + f.getEntryPoint() + " size=" + f.getBody().getNumAddresses() + " ===== */");
            if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                pw.println(res.getDecompiledFunction().getC());
                ok++;
            } else {
                pw.println("// FAILED " + (res == null ? "null" : res.getErrorMessage()));
            }
        }
        pw.close();
        println("DONE total=" + total + " ok=" + ok + " out=" + outPath);
    }
}
