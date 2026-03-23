partition :: Int -> [Int] -> ([Int], [Int])
-- partition n [] = ([],[])
partition n x = ([a | a <- x, a < n], [a | a <- x, a > n])

main :: IO()
main = print partition 3 [6,3,8,2,5,1]
