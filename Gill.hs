--number :: [Int] -> Int
--number = foldl (\acc x -> acc * 10 + x) 0
--number n = foldl (\acc x -> acc * 10 + x) 0 n
number :: [Int] -> Int
number [x] = x
number (x:xs) = mod x 10 + 10 * number xs

generator1 :: [([Int], [Int], [Int])]
generator1 = 
    [(s1, s2, s3) |
    d1 <- [0..9],
    d2 <- [0..9], d2 /= d1,
    d3 <- [0..9], d3 /= d1, d3 /= d2,
    let s1 = [d1,d2,d3],
    
    d4 <- [0..9], notElem d4 s1,
    d5 <- [0..9], notElem d5 s1, d5 /= d4,
    d6 <- [0..9], notElem d6 s1, d6 /= d4, d6 /= d5,
    let s2 = [d4,d5,d6],
    
--    let remaining = [0..9] \\ (s1 ++ s2),
--    d7 <- remaining,
--    d8 <- remaining \\ [d7],
--    d9 <- remaining \\ [d7,d8],

    d7 <- [0..9], notElem d7 (s1 ++ s2),
    d8 <- [0..9], notElem d7 (s1 ++ s2), d8 /= d7,
    d9 <- [0..9], notElem d7 (s1 ++ s2), d9 /= d8, d9 /= d7,
    let s3 = [d7,d8,d9]]

isPrime :: Int -> Bool
isPrime n 
    | n < 2 = False
    | otherwise = all (\x -> mod n x /= 0) [2..sqrt n]
--    | otherwise = all (\x -> mod n x /= 0) [2..isqrt n]
--    where isqrt = floor . sqrt . fromIntegral

equallySpaced :: Int -> Int -> Int -> Bool
equallySpaced a b c = b - a == c - b

sumIsOdd :: [Int] -> Bool
sumIsOdd xs = mod (sum xs) 2 == 1

selector1 :: ([Int], [Int], [Int]) -> Bool
selector1 (s1, s2, s3) = 
    let n1 = number s1
        n2 = number s2
        n3 = number s3
        nums = sort [n1, n2, n3]
    in  all sumIsOdd [s1, s2, s3] &&
        all isPrime [n1, n2, n3] &&
        equallySpaced (nums !! 0) (nums !! 1) (nums !! 2)

main :: IO ()
--main = print(number [1,2,3])
main = print(filter selector1 generator1)
