!val = i32
!svec = !secret.secret<tensor<?x!val>>

// Elementwise square activation as a standalone Biscotti kernel.
// Base case squares every element; dead recursive branch only exists to
// satisfy the recursive-call-vectorization entry shape (base fires at n=1).
func.func @square(
    %X : !svec,
    %n : !val { biscotti.progress_argument = 1 }
) -> !svec {
    %c1 = arith.constant 1 : !val
    %c2 = arith.constant 2 : !val
    %cond = arith.cmpi sle, %n, %c1 : !val
    cf.cond_br %cond, ^base, ^recursive { biscotti.base_condition = 0 }

^base:
    %result_base = secret.generic(%X : !svec) {
        ^bb0(%x: tensor<?x!val>):
            %sq = arith.muli %x, %x : tensor<?x!val>
            secret.yield %sq : tensor<?x!val>
    } -> (!svec)
    return %result_base : !svec

^recursive:
    %half = arith.divsi %n, %c2 : !val
    %rec = call @square(%X, %half) { biscotti.recursive_call = 0 } : (!svec, !val) -> !svec
    return %rec : !svec
}

!inputvec = !secret.secret<tensor<16xi32>>
func.func @main(%X : !inputvec) -> !inputvec {
    %c1 = arith.constant 1 : !val

    %x_dyn = secret.generic(%X : !inputvec) {
    ^bb0(%x: tensor<16xi32>):
        %cast = tensor.cast %x : tensor<16xi32> to tensor<?xi32>
        secret.yield %cast : tensor<?xi32>
    } -> !svec

    %result = call @square(%x_dyn, %c1)
        { biscotti.call = 0 } : (!svec, !val) -> !svec

    %result_static = secret.generic(%result : !svec) {
    ^bb0(%r: tensor<?xi32>):
        %cast = tensor.cast %r : tensor<?xi32> to tensor<16xi32>
        secret.yield %cast : tensor<16xi32>
    } -> !inputvec

    return %result_static : !inputvec
}
