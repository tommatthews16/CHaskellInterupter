prime :: Int -> Bool
prime n
    | n < 2 = False
    | n == 2 = True
    | even n = False
--    | otherwise = not $ any (\x -> mod n x == 0) [3,5..isqrt n]
--  where
--    isqrt = floor . sqrt . fromIntegral

generator :: [((Int, Int, Int), (Int, Int, Int), (Int, Int, Int))]
generator =
    [ ((a1, a2, a3), (b1, b2, b3), (c1, c2, c3))
    | a1 <- [1..9]
    , b1 <- [2..9]
    , c1 <- [3..9]
    , a2 <- [0..9]
    , b2 <- [0..9]
    , c2 <- [0..9]
    , a3 <- [0..9]
    , b3 <- [0..9]
    , c3 <- [0..9]
    ]

selector :: ((Int, Int, Int), (Int, Int, Int), (Int, Int, Int)) -> Bool
selector ((a1, a2, a3), (b1, b2, b3), (c1, c2, c3)) = 
    let 
        vals = [a1, a2, a3, b1, b2, b3, c1, c2, c3]
        a = 100 * a1 + 10 * a2 + a3
        b = 100 * b1 + 10 * b2 + b3
        c = 100 * c1 + 10 * c2 + c3
    in b > a && c > b && b - a == c - b && length (nub vals) == 9 && (mod (a + b + c) 2 == 1) && prime a && prime b && prime c

toNumber :: [((Int, Int, Int), (Int, Int, Int), (Int, Int, Int))] -> [(Int, Int, Int)]
toNumber [] = []
toNumber (((a1, a2, a3), (b1, b2, b3), (c1, c2, c3)):xs) =
    [((100 * a1 + 10 * a2 + a3), (100 * b1 + 10 * b2 + b3), (100 * c1 + 10 * c2 + c3))] ++ toNumber xs

main :: IO ()
main = do 
    print (toNumber (filter selector generator))
--    print generator
