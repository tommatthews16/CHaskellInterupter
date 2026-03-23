digits :: Int -> [Int]
digits n
    | n < 10    = [n]
    | otherwise = digits (div n 10) ++ [mod n 10]

hasThreeDifferentDigits :: Int -> Bool
hasThreeDifferentDigits n = 
    let sqDigits = digits (n * n)
    in length sqDigits == 3 && length (nub sqDigits) == 3

validNumbers :: [Int]
validNumbers = [n | n <- [10..31], 
                   let sq = n * n,
                   sq >= 100 && sq <= 999,
                   hasThreeDifferentDigits n]

generator2 :: [(Int, Int, Int, Int, Int, Int, Int, Int)]
generator2 = [(a1,a2,a3,a4,a5,a6,a7,a8) |
    a4 <- validNumbers,  -- Lucy (smallest)
    a1 <- validNumbers, a1 > a4,  -- Alan
    a2 <- validNumbers, a2 > a4,  -- Cary
    a2 /= a1,
    a3 <- validNumbers, a3 > a4,  -- James
    a3 /= a1, a3 /= a2,
    a5 <- validNumbers, a5 > a4,  -- Nick
    a5 /= a1, a5 /= a2, a5 /= a3,
    a6 <- validNumbers, a6 > a4,  -- Ricky
    a6 /= a1, a6 /= a2, a6 /= a3, a6 /= a5,
    a7 <- validNumbers, a7 > a4,  -- Steve
    a7 /= a1, a7 /= a2, a7 /= a3, a7 /= a5, a7 /= a6,
    a8 <- validNumbers, a8 > a4,  -- Victor
    a8 /= a1, a8 /= a2, a8 /= a3, a8 /= a5, a8 /= a6, a8 /= a7]

haveCommonLetter :: String -> String -> Bool
haveCommonLetter s1 s2 = not $ null $ intersect (map toLower s1) (map toLower s2)

haveCommonDigit :: Int -> Int -> Bool
haveCommonDigit n1 n2 = not $ null $ intersect (digits (n1 * n1)) (digits (n2 * n2))

selector2 :: (Int, Int, Int, Int, Int, Int, Int, Int) -> Bool
selector2 (a1,a2,a3,a4,a5,a6,a7,a8) = 
    let names = ["alan", "cary", "james", "lucy", "nick", "ricky", "steve", "victor"]
        ages = [a1,a2,a3,a4,a5,a6,a7,a8]
        pairs = [(n1,n2,a1,a2) | 
                 (n1,a1) <- zip names ages,
                 (n2,a2) <- zip names ages,
                 n1 < n2]
    in all (\(n1,n2,a1,a2) -> haveCommonLetter n1 n2 == haveCommonDigit a1 a2) pairs

main :: IO ()
main = print filter selector generator
