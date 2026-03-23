generator2 :: [(Int,Int,Int,Int,Int,Int,Int,Int)]
generator2 =
    [(a,b,c,l,n,r,s,v) |
        l <- [10..31],  -- Lucy (smallest)
        a <- [l+1..31], -- Alan
        b <- [l+1..31], -- Cary
        c <- [l+1..31], -- James
        n <- [l+1..31], -- Nick
        r <- [l+1..31], -- Ricky
        s <- [l+1..31], -- Steve
        v <- [l+1..31], -- Victor
        a /= b, a /= c, a /= n, a /= r, a /= s, a /= v,
        b /= c, b /= n, b /= r, b /= s, b /= v,
        c /= n, c /= r, c /= s, c /= v,
        n /= r, n /= s, n /= v,
        r /= s, r /= v,
        s /= v,
        all isThreeDigitSquareWithDifferentDigits [a,b,c,l,n,r,s,v]]
    where
        isThreeDigitSquareWithDifferentDigits x =
            let sq = x * x
                digs = digits sq
            in length digs == 3 && length (nub digs) == 3 && head digs /= 0

digits :: Int -> [Int]
digits 0 = [0]
digits n = reverse (helper n)
    where
        helper 0 = []
        helper n = (n `mod` 10) : helper (n `div` 10)
        
hasCommonChar :: String -> String -> Bool
hasCommonChar s1 s2 = not $ null $ intersect (map toLower s1) (map toLower s2)

hasCommonDigit :: [Int] -> [Int] -> Bool
hasCommonDigit d1 d2 = not $ null $ intersect d1 d2

-- Main selector function
selector2 :: (Int,Int,Int,Int,Int,Int,Int,Int) -> Bool
selector2 (a,b,c,l,n,r,s,v) = 
    let -- Names of the people
        names = ["alan","cary","james","lucy","nick","ricky","steve","victor"]
        -- Ages squared and converted to digit lists
        ages = map digits [a*a, b*b, c*c, l*l, n*n, r*r, s*s, v*v]
        -- Generate all pairs of indices
        pairs = [(i,j) | i <- [0..7], j <- [0..7], i < j]
        -- Check each pair
        checkPair (i,j) = 
            hasCommonChar (names !! i) (names !! j) == 
            hasCommonDigit (ages !! i) (ages !! j)
    in all checkPair pairs
        
main :: IO ()
main = print (filter selector2 generator2)
