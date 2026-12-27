cell
n0 lda state,y
 sta v00+1
 sta v01+1
 sta v02+1
 sta v03+1
 sta v04+1
 sta v05+1
 sta v06+1
 sta v07+1
n1 lda state,y
 sta v10+1
 sta v11+1
 sta v12+1
 sta v13+1
 sta v14+1
 sta v15+1
 sta v16+1
 sta v17+1
n2 lda state,y
 sta v20+1
 sta v21+1
 sta v22+1
 sta v23+1
 sta v24+1
 sta v25+1
 sta v26+1
 sta v27+1
n3 lda state,y
 sta v30+1
 sta v31+1
 sta v32+1
 sta v33+1
 sta v34+1
 sta v35+1
 sta v36+1
 sta v37+1
n4 lda state,y
 sta v40+1
 sta v41+1
 sta v42+1
 sta v43+1
 sta v44+1
 sta v45+1
 sta v46+1
 sta v47+1
n5 lda state,y
 sta v50+1
 sta v51+1
 sta v52+1
 sta v53+1
 sta v54+1
 sta v55+1
 sta v56+1
 sta v57+1
n6 lda state,y
 sta v60+1
 sta v61+1
 sta v62+1
 sta v63+1
 sta v64+1
 sta v65+1
 sta v66+1
 sta v67+1
n7 lda state,y
 sta v70+1
 sta v71+1
 sta v72+1
 sta v73+1
 sta v74+1
 sta v75+1
 sta v76+1
 sta v77+1
n8 lda state,y
 sta v80+1
 sta v81+1
 sta v82+1
 sta v83+1
 sta v84+1
 sta v85+1
 sta v86+1
 sta v87+1
 lda #0
 sta res
 clc
v07 lda t07
v17 adc t17
v27 adc t27
v37 adc t37
v47 adc t47
v57 adc t57
v67 adc t67
v77 adc t77
v87 adc t87
 cmp #129
 rol res
 clc
v06 lda t06
v16 adc t16
v26 adc t26
v36 adc t36
v46 adc t46
v56 adc t56
v66 adc t66
v76 adc t76
v86 adc t86
 cmp #128
 rol res
 clc
v05 lda t05
v15 adc t15
v25 adc t25
v35 adc t35
v45 adc t45
v55 adc t55
v65 adc t65
v75 adc t75
v85 adc t85
 cmp #128
 rol res
 clc
v04 lda t04
v14 adc t14
v24 adc t24
v34 adc t34
v44 adc t44
v54 adc t54
v64 adc t64
v74 adc t74
v84 adc t84
 cmp #128
 rol res
 clc
v03 lda t03
v13 adc t13
v23 adc t23
v33 adc t33
v43 adc t43
v53 adc t53
v63 adc t63
v73 adc t73
v83 adc t83
 cmp #128
 rol res
 clc
v02 lda t02
v12 adc t12
v22 adc t22
v32 adc t32
v42 adc t42
v52 adc t52
v62 adc t62
v72 adc t72
v82 adc t82
 cmp #128
 rol res
 clc
v01 lda t01
v11 adc t11
v21 adc t21
v31 adc t31
v41 adc t41
v51 adc t51
v61 adc t61
v71 adc t71
v81 adc t81
 cmp #127
 rol res
 clc
v00 lda t00
v10 adc t10
v20 adc t20
v30 adc t30
v40 adc t40
v50 adc t50
v60 adc t60
v70 adc t70
v80 adc t80
 cmp #129
 rol res
 lda res
 rts
