isPrime :: Int -> Bool
isPrime n
    | n < 2 = False
    | otherwise = all (\x -> mod n x /= 0) [2..sqrt n]

main :: IO ()
main = print(isPrime 5)
--main = print(map isPrime [1,2,3,4,5,6,7,8,9])
