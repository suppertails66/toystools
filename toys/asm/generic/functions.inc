;========================================
; functions
;========================================

  ;=======================
  ; 
  ;=======================
  
  .expfunc roundToBound(value,boundary),(((value+(boundary-1))/boundary)*boundary)
  .expfunc roundToHalfBound(value),(roundToBound(value, 2))
  .expfunc roundToWordBound(value),(roundToBound(value, 4))
  
  ; DON'T EVEN BOTHER. armips will crash at the drop of a hat if you try to
  ; use expfuncs for ceil()/floor(). god knows why.
  ; i was modifying the code anyway, so i ended up putting in a builtin
  ; ceil() just to get this functionality to actually work.
  
  ; hacky; frac(float(value)) would probably be more correct, but i don't trust
  ; that not to pull some ridiculous float shenanigans that result in
  ; an answer i don't want
;   .expfunc ceil(value),( (float(int(value)) < float(value)) ? int(value + 1) : int(value) )
; ;   .expfunc ceil(value),( (frac(value) != 0) ? (int(value) + 1) : int(value) )
;   .expfunc floor(value),( int(value) )

  ;=======================
  ; 
  ;=======================
  
  .expfunc getPVar(name),(getVar(getVar(name)))
