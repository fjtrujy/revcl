# Statement checker formatter return ownership

The explicit array flag (`bool array=(type.flags>>8)&1`) together with returning the result of the stream insertion chain directly recovers 6088 of 6119 original instruction bytes in `Check(ASTStmt*)`, previously 3126. Both historical compiler snapshots independently reproduce the same region record, including 359 authenticated instruction relocations and the original 6119-byte extent.

The matched regions are [0,42), [49,937), [950,1004), and [1015,6119). The indirect dispatch instruction remains excluded, and two short instruction spans still differ. This is a region checkpoint, not a protected partial or an exact function claim. The previous checkpoint is retained as a control.

Source: `vuc/probes/CheckASTStmtFormatterReturnNov29.cpp`; manifest: `vuc/config/experimental_statement_checker_formatter_return_regions.json`. The selected experimental region total rises to 12902/61687. No strict verifier changes.

## Promotion to protected partial

After the region gain, the unchanged strict comparator independently authenticated the entire 6119-byte extent, all 360 instruction relocations, 158 literal bytes, the 28-byte Type name array and all ten switch destinations (40 bytes). Both compiler snapshots returned 6105/6119 matching bytes with the same 14 differing offsets. The 17 LSDA call-site records and their serialized bytes also agree in the Jan25 object. The remaining differences concern the order of the argument address stores and the base registers of two `Type::Merge` member stores. This is not exact acceptance.

The new selected strict recipe is `vuc/config/check_ast_stmt_formatter_return_partial_nov29.json`. Its 6105 bytes replace, rather than add to, the 6088 regional bytes; the region manifest is retained as historical evidence. The inventory now selects ten original-size partials (9637/35315 bytes) and five region experiments (6814/55568 bytes). Both compiler reports and the candidate ledger are in `tmp/vuc-agent64/results/`.
