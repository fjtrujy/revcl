# Statement checker formatter return ownership

The explicit array flag (`bool array=(type.flags>>8)&1`) together with returning the result of the stream insertion chain directly recovers 6088 of 6119 original instruction bytes in `Check(ASTStmt*)`, previously 3126. Both historical compiler snapshots independently reproduce the same region record, including 359 authenticated instruction relocations and the original 6119-byte extent.

The matched regions are [0,42), [49,937), [950,1004), and [1015,6119). The indirect dispatch instruction remains excluded, and two short instruction spans still differ. This is a region checkpoint, not a protected partial or an exact function claim. The previous checkpoint is retained as a control.

Source: `vuc/probes/CheckASTStmtFormatterReturnNov29.cpp`; manifest: `vuc/config/experimental_statement_checker_formatter_return_regions.json`. The selected experimental region total rises to 12902/61687. No strict verifier changes.
