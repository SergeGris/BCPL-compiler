# PCPL Audit XLSX Summary

## Sheet: README (rows: 6)
Columns: key, value

## Sheet: Artifacts (rows: 15)
Columns: name, type, first_year, milestones, one_line_features, primary_url
Top values:
- Type: BCPL compiler IL(1); BCPL system on VM(1); Bootstrap IL(1); Didactic language(1); Historic BCPL distro(1); Language + compiler(1); Language + toolchain(1); MCPL native IR(1); MCPL VM(1); Music DSL/tools(1)

## Sheet: DialectIndex (rows: 6)
Columns: dialect, what, primary_doc, source_url
Top values:
- Dialect: CINTCODE(1); INTCODE(1); MIAL(1); MINTCODE(1); OCODE(1); SIAL(1)

## Sheet: OCODE (rows: 23)
Columns: category, mnemonic, operands, stack_effect, reads, writes, mem_access, description, source_url
Top values:
- Category: load(6); arith(3); store(3); unary(3); branch(2); return(2); call(1); jump(1); PIC(1); portability(1)

## Sheet: INTCODE_core (rows: 8)
Columns: mnemonic, operands, effect, reads, writes, mem_access, description

## Sheet: INTCODE_aux (rows: 25)
Columns: mnemonic, description

## Sheet: CINTCODE (rows: 14)
Columns: category, mnemonic, operands, effect, reads, writes, mem_access, description, source_url
Top values:
- Category: arith(3); branch(2); load(2); store(2); call(1); indirect(1); jump(1); meta(1); return(1)

## Sheet: MINTCODE (rows: 11)
Columns: category, mnemonic, operands, effect, reads, writes, mem_access, description, source_url
Top values:
- Category: feature(2); arith(1); branch(1); call(1); global(1); load(1); logic(1); meta(1); return(1); store(1)

## Sheet: MIAL (rows: 6)
Columns: category, mnemonic, operands, effect, reads, writes, mem_access, description, source_url
Top values:
- Category: branch(1); call(1); load(1); move(1); return(1); store(1)

## Sheet: SIAL (rows: 7)
Columns: category, mnemonic, operands, effect, reads, writes, mem_access, description, source_url
Top values:
- Category: arith(1); branch(1); call(1); fp(1); load(1); return(1); store(1)

## Sheet: MappingRules (rows: 21)
Columns: from_dialect, from_form, to_dialect, to_form, notes

## Sheet: EquivalenceChecks (rows: 4)
Columns: lemma, holds, explanation

## Sheet: URL_Audit (rows: 27)
Columns: name, kind, url, what, used_by_sheets

## Sheet: Coverage (rows: 12)
Columns: sheet, row_count, notes
