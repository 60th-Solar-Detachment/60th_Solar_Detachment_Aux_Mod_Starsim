/*
 * Escapes text for structured text
 *
 * Arguments:
 * Text <STRING>
 *
 * Return Value:
 * Escaped text <STRING>
 */
((_this regexReplace ["&", "&amp;"]) regexReplace ["<", "&lt;"]) regexReplace [">", "&gt;"]
