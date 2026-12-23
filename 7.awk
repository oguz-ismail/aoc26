# pipe to `z3 -in'
BEGIN {
	FS = " |,"
	print "(define-fun off ((px Real) (py Real) (qx Real) (qy Real) (dx Real) (dy Real)) Bool"
	print "(and (= px (+ qx dx)) (= py (+ qy dy))))"
	print "(define-fun mid ((mx Real) (my Real) (ax Real) (ay Real) (bx Real) (by Real)) Bool"
	print "(and (= (* mx 2.0) (+ ax bx)) (= (* my 2.0) (+ ay by))))"
}
!seen[$1]++ {
	print "(declare-const "$1"x Real)"
	print "(declare-const "$1"y Real)"
}
/at/ {
	print "(assert (and (= "$1"x "$4".0) (= "$1"y "$5".0)))"
	next
}
!seen[$6]++ {
	print "(declare-const "$6"x Real)"
	print "(declare-const "$6"y Real)"
}
/from/ {
	dx = $3 < 0 ? "(- "(-$3)".0)" : +$3".0"
	dy = $4 < 0 ? "(- "(-$4)".0)" : +$4".0"
	print "(assert (off "$1"x "$1"y "$6"x "$6"y "dx" "dy"))"
	next
}
!seen[$4]++ {
	print "(declare-const "$4"x Real)"
	print "(declare-const "$4"y Real)"
}
{
	print "(assert (mid "$1"x "$1"y "$4"x "$4"y "$6"x "$6"y))"
}
END {
	print "(check-sat)"
	print "(get-value (SHOVELx SHOVELy))"
	print "(get-value (Xx Xy))"
}
