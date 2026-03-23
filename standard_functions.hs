show :: Int -> String
show v = v

putStrLn :: String -> IO ()
putStrLn v = v

print :: String -> IO ()
print v = v

head :: [a] -> a
head (x:_) = x

tail :: [a] -> [a]
tail [] = []
tail (_:xs) = xs

last :: [a] -> a
last [x] = x
last (_:xs) = last xs

nit :: [a] -> [a]
nit [x] = []
nit (x:xs) = x:(nit xs)

mod :: Int -> Int -> Int
mod x y = x / y
--mod x y = x - (x / y) * y

even :: Int -> Bool
even x = if mod x 2 == 0 then True else False

odd :: Int -> Bool
odd x = if mod x 2 == 1 then True else False

length :: [a] -> a
length [] = 0
length (x:xs) = 1 + length xs

elem :: a -> [a] -> Bool
elem val [] = False
elem val (x:xs) = if x == val then True else elem val xs

notElem :: a -> [a] -> Bool
notElem val [] = True
notElem val (x:xs) = if x /= val then notElem val xs else False

nub :: [a] -> [a]
nub [] = []
nub (x:xs) = if elem x xs then xs else x:(nub xs)

filter :: (a -> Bool) -> [a] -> [a]
filter f x = [y | y <- x, f y]

map :: (a -> b) -> [a] -> [b]
map f [] = []
map f (x:xs) = f x : map f xs 

foldl :: (b -> a -> b) -> b -> [a] -> b
foldl f acc [] = acc
foldl f acc (x:xs) = foldl f (f acc x) xs

foldr :: (b -> a -> b) -> b -> [a] -> b
foldr f acc [] = acc
foldr f acc (x:xs) = f (foldl f acc xs) x

all :: (a -> Bool) -> [a] -> Bool
all f [] = True
all f (x:xs) = if f x then all f xs else False

sum :: [Int] -> Int
sum [] = 0
sum [x] = x
sum (x:xs) = x + sum xs

-- dont really want these functions here
merge :: [a] -> [a] -> [a]
merge [] ys = ys
merge xs [] = xs
merge (x:xs) (y:ys)
  | x <= y    = x : merge xs (y:ys)
  | otherwise = y : merge (x:xs) ys

split :: [a] -> ([a], [a])
split [] = ([], [])
split [x] = ([x], [])
split (x:y:xs) =
  let (xs1, xs2) = split xs
  in (x:xs1, y:xs2)

sort :: [a] -> [a]
sort [] = []
sort [x] = [x]
sort xs =
  let (left, right) = split xs
  in merge (sort left) (sort right)

fromIntegral :: Int -> Float
fromIntegral x = x

floor :: Float -> Int
floor x = x

abs :: a -> a
abs x
    | x < 0 = -x
    | otherwise = x

sqrt :: Float -> Float
sqrt x = x

--sqrt :: Float -> Float
--sqrt n
--    | n < 0     = -1 -- doesnt support errors yet: error "Negative input"
--    | n == 0    = 0
--    | otherwise = newton n 0.001 (n / 2) -- 1e-15  Start with a reasonable guess (n / 2)
--  where
--    newton :: Float -> Float -> Float -> Float
--    newton n epsilon guess
--        | abs (guess^2 - n) < epsilon = guess -- Stop when error is less than epsilon
--        | otherwise = newton n epsilon ((guess + n / guess) / 2)

div :: Int -> Int -> Int
div x y = x / y

not :: Bool -> Bool
not True = False
not False = True

null :: [a] -> Bool
null [] = True
null (x:xs) = False

delete :: a -> [a] -> [a]
delete _ [] = []
delete x (y:ys) 
    | x == y    = ys
    | otherwise = y : delete x ys

intersect :: [a] -> [a] -> [a]
intersect [] _ = []
intersect _ [] = []
intersect (x:xs) ys
    | elem x ys = x : intersect xs (delete x ys)
    | otherwise = intersect xs ys

zip :: [a] -> [b] -> [(a, b)]
zip [] _ = []
zip _ [] = []
zip (x:xs) (y:ys) = (x, y) : zip xs ys

take :: Int -> [a] -> [a]
take n _ 
     | n <= 0 =  []
take _ [] =  []
take n (x:xs) =  x : take (n-1) xs
